#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "csv_reader.h"

                                          
typedef enum{                               //etat de la victime
    UNHURT = 1,
    KILLED = 2,
    SERIOUS = 3,
    LIGHT = 4
}Severity;

                                        
typedef struct Chainon{             //pour liste chaînée qui stock les id d'accidents déjà vu
    uint64_t collision_id;
    struct Chainon *suivant;
}Chainon;


typedef struct{                     //regroupe les stats d'une année
    int accidents;       
    int unhurt;         
    int killed;          
    int serious;  
    int light;    
    Chainon *IDseen;    
}YearData;


void init_years(YearData years[], int nb_years){             //initialisation du tableau de structures pour toutes les années
    for(int i = 0; i < nb_years; i++){
        years[i].accidents = 0;
        years[i].unhurt = 0;
        years[i].killed = 0;
        years[i].serious = 0;
        years[i].light = 0;
        years[i].IDseen = NULL;
    }
}


void free_years(YearData years[], int nb_years){             //liberation de tous les chainons de chaque annee
    for(int i = 0; i < nb_years; i++){
        Chainon *noeud = years[i].IDseen;
        while(noeud != NULL){
            Chainon *tmp = noeud->suivant;
            free(noeud);
            noeud = tmp;
        }
        years[i].IDseen = NULL;
    }
}


int register_collision(YearData *year_data, uint64_t collision_id){
    int already_seen = 0;                           //sert à savoir si l'accident a déjà été comptabilisé pour cette année
    Chainon *courant = year_data->IDseen;

    while(courant != NULL){
        if(courant->collision_id == collision_id){
            already_seen = 1;
        }
        courant = courant->suivant;
    }

    //accident pas encore vu -> on l'ajoute à la liste chaînée et on incrémente le compteur d'accidents
    if(already_seen == 0){
        Chainon *nouveau = malloc(sizeof(Chainon));
        if(nouveau == NULL){
            return -1;
        }

        nouveau->collision_id = collision_id;
        nouveau->suivant = year_data->IDseen;
        year_data->IDseen = nouveau;
        year_data->accidents++;
    }

    return 0;
}


void update_severity(YearData *year_data, int severity){            //mise a jour du compteur de gravite correspondant a la victime
    if(severity == UNHURT){
        year_data->unhurt++;
    }
    else if(severity == KILLED){
        year_data->killed++;
    }
    else if(severity == SERIOUS){
        year_data->serious++;
    }
    else if(severity == LIGHT){
        year_data->light++;
    }
}


void year_menu(YearData years[], int nb_years){
    int chosen_year = -1;
    while(chosen_year != 0){       //menu simple pour interroger plusieurs annees (0 pour quitter)
        printf("\nEntrez une annee entre 2005 et 2024 (0 pour quitter) : ");

        if(scanf("%d", &chosen_year) != 1){
            int c;
            while((c = getchar()) != '\n' && c != EOF){}     //vide le reste de la ligne en cas de saisie invalide
            printf("Saisie invalide.\n");
            chosen_year = -1;
        }
        else if(chosen_year == 0){
            printf("Fin de la consultation \n");
        }
        else if(chosen_year < 2005 || chosen_year > 2024){
            printf("Veuillez saisir une annee comprise entre 2005 et 2024.\n");
        }
        else{
            int idx = chosen_year - 2005;
            if(idx >= 0 && idx < nb_years){
                printf("Annee %d -> accidents: %d , indemnes: %d , tues: %d , graves: %d , legers: %d\n", chosen_year, years[idx].accidents, years[idx].unhurt, years[idx].killed, years[idx].serious, years[idx].light);
            }
        }
    }
}


int main(int argc, char *argv[]){

    if(argc != 2){                 //verifie que le fichier CSV est passe en argument
        printf("Erreur, lancer avec : %s <fichier.csv>\n", argv[0]);
        return 1;
    }

    FILE *file = open_csv(argv[1]);     //ouverture du CSV et verif avec csv_reader
    if(file == NULL){
        return 1;
    }

    YearData years[20];
    init_years(years, 20);

    Victim a;
    int read_status;

    while((read_status = read_next_victim(file, &a)) == 1){        //lit victime du fichier CSV tant qu'il n'y a pas d'erreur
        if(a.year >= 2005 && a.year <= 2024){

            int index = a.year - 2005;

            if(register_collision(&years[index], a.collision_id) != 0){
                fclose(file);
                free_years(years, 20);
                return 1;
            }

            update_severity(&years[index], a.severity);
        }
    }

    fclose(file);

    if(read_status == -1){         //erreur de lecture du fichier CSV
        free_years(years, 20);
        return 1;
    }

    year_menu(years, 20);
    free_years(years, 20);

    return 0;
}
