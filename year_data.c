#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "csv_reader.h"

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
    while(chosen_year != 0){       //menu pour interroger plusieurs annees (0 pour quitter)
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
        else if(chosen_year < START_YEAR || chosen_year > END_YEAR){
            printf("Veuillez saisir une annee comprise entre 2005 et 2024.\n");
        }
        else{
            int idx = chosen_year - START_YEAR;
            if(idx >= 0 && idx < nb_years){
                printf("Annee %d -> accidents: %d , indemnes: %d , tues: %d , graves: %d , legers: %d\n", chosen_year, years[idx].accidents, years[idx].unhurt, years[idx].killed, years[idx].serious, years[idx].light);
            }
        }
    }
}

int year_data(FILE *file){
    if(file == NULL){
        return 1;
    }

    YearData years[NB_YEARS];
    init_years(years, NB_YEARS);

    Victim a;
    int read_status;

    while((read_status = read_next_victim(file, &a)) == 1){        //lit victime du fichier CSV tant qu'il n'y a pas d'erreur
        if(a.year >= START_YEAR && a.year <= END_YEAR){

            int index = a.year - START_YEAR;

            if(register_collision(&years[index], a.collision_id) != 0){
                free_years(years, NB_YEARS);
                return 1;
            }

            update_severity(&years[index], a.severity);
        }
    }

    if(read_status == -1){                         //erreur de lecture du fichier CSV
        free_years(years, NB_YEARS);
        return 1;
    }

    year_menu(years, NB_YEARS);
    free_years(years, NB_YEARS);

    return 0;
}

//Partie Bonus de year_data

int year_choice2_value(YearData a, int choice2){      //renvoie le paramètre que l'on cherche en fonction du choix fais
    if(choice2 == 1){
      return a.accidents;
    }
    else if(choice2 == 2){
      return a.killed;
    }
    else if(choice2 == 3){
      return a.serious + a.light;
    }
    return 0;
}

void bonus_year_data(YearData years[], int nb_years){
    int choice = 0;
    int choice2 = 0;

    printf("Meilleure / Pire annee\n");
    printf("( 1 = meilleur, 2 = pire, 3 = les deux ) :\n");
    
    while(choice < 1 || choice > 3){                                // tant qu'une valeur valide n'est pas rentré on arrete pas
      printf("Votre choix ( 1 a 3 ) :");
      
      if(scanf("%d", &choice) != 1){
        int c;
        while((c = getchar()) != '\n' && c != EOF){}
        printf("Saisie invalide.\n");
        choice = 0;
      }
      
      else if(choice < 1 || choice > 3){
        printf("Choix invalide.\n");
      }
    }

    printf("Critère : 1 = accidents, 2 = morts, 3 = blesses) ");
    
    while(choice2 < 1 || choice2 > 3){                //tant qu'une valeur valide n'est pas rentré on arrete pas
      printf("Votre choix ( 1 a 3 ) :");
      if(scanf("%d", &choice2) != 1){
        int c;
        while((c = getchar()) != '\n' && c != EOF){}
        printf("Saisie invalide.\n");
        choice2 = 0;
      }

      else if(choice2 < 1 || choice2 > 3){
        printf("Critere invalide.\n");
      }
    }

    int best_idx = 0;
    int worst_idx = 0;
    int calculbest = 0;
    int calculworst = 0;
    int best_val = year_choice2_value(years[0], choice2);   //initialise min et max avec la premiere annee
    int worst_val = best_val;

    for(int i = 1; i < nb_years; i++){                        //parcourt toutes les annees pour trouver min et max
        int val = year_choice2_value(years[i], choice2);
        if(val < best_val){
            best_val = val;
            best_idx = i;
        }
        if(val > worst_val){
            worst_val = val;
            worst_idx = i;
        }
    }
    
    calculbest = START_YEAR + best_idx;                //convertie  l'indice en annee reelle
    calculworst = START_YEAR + worst_idx;
    

    if(choice == 1 || choice == 3){
        printf("Meilleure annee : %d avec %d \n", calculbest, best_val);
    }
    if(choice == 2 || choice == 3){
        printf("Pire annee : %d avec %d \n", calculworst, worst_val);
    }
}
