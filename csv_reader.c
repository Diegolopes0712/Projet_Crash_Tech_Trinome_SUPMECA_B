#include "csv_reader.h"
#include <stdlib.h>
#include <string.h>

#define CATEGORIES "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose"


int victim_age(Victim a){                                 //calcul l'age de la victime au moment de l'accident
    if(a.birth_year == 0 || a.birth_year > a.year){
        return -1;
    }
    int age = a.year - a.birth_year;
    if(age > 120){
        return -1;
    }
    return age;
}


FILE *open_csv(const char *filepath){                     //ouvre le fichier csv et verifie la premiere ligne d'en-tete
    FILE *f = fopen(filepath, "r");
    if(f == NULL){
        printf("Erreur ouverture fichier %s\n", filepath);
        return NULL;
    }

    char line[200];
    if(fgets(line, sizeof(line), f) == NULL){
        printf("Erreur : fichier vide\n");
        fclose(f);
        return NULL;
    }

    int len = strlen(line);
    while(len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' || line[len - 1] == ' ')){     // \r  pour fichier csv enregistré depuis windows
        line[len - 1] = '\0';
        len--;
    }

    if(strcmp(line, CATEGORIES) != 0){                     //verifie que la premiere ligne du fichier est bien les 9 catégories attendues 
        printf("Erreur : en-tete du fichier invalide\n");
        fclose(f);
        return NULL;
    }

    return f;
}


int read_next_victim(FILE *f, Victim *a){                  //lit la victime suivante : renvoie 1 si lue, 0 si fin du fichier, -1 si erreur
    char line[200];

    while(fgets(line, sizeof(line), f) != NULL){
        char *columns[9];
        int col_count = 1;
        columns[0] = line;

        for(int j = 0; line[j] != '\0'; j++){
            if(line[j] == '\n' || line[j] == '\r'){
                line[j] = '\0';
            }
            if(line[j] == ';' && col_count < 9){
                line[j] = '\0';
                columns[col_count] = &line[j + 1];
                col_count++;
            }
        }

        if(col_count == 9){                                                                 //verif colonnes obligatoires sont non vide
            if(columns[0][0] == '\0' || columns[1][0] == '\0' || columns[4][0] == '\0' || columns[5][0] == '\0'){
                printf("Erreur : champ obligatoire manquant\n");
                return -1;
            }

            int tmp; // variable signee temporaire car uint8_t et uint16_t ne peuvent pas stocker d'entier negatif (ex: -1 dans le CSV)

            a->year = atoi(columns[0]);
            a->collision_id = atoll(columns[1]);

            strncpy(a->vehicle_id, columns[2], VEHICLE_ID_SIZE - 1);
            a->vehicle_id[VEHICLE_ID_SIZE - 1] = '\0';

            if(a->year < 2005 || a->year > 2028){                           //verification de l'année 
                printf("Erreur : annee invalide\n");
                return -1;
            }
           
            tmp = atoi(columns[3]);
            if(tmp < 0){                        //met toutes les infos non renseignées ou aberrantes à 0
                a->location = 0;
            }
            else{
                a->location = tmp;
            }

            tmp = atoi(columns[4]);
            if(tmp < 1 || tmp > 3){
                a->user_type = 0;
            }
            else{
                a->user_type = tmp;
            }

            tmp = atoi(columns[5]);
            if(tmp < 1 || tmp > 4){
                a->severity = 0;
            }
            else{
                a->severity = tmp;
            }

            tmp = atoi(columns[6]);
            if(tmp != 1 && tmp != 2){
                a->gender = 0;
            }
            else{
                a->gender = tmp;
            }

            tmp = atoi(columns[7]);
            if(tmp < 1900 || tmp > a->year){
                a->birth_year = 0;
            }
            else{
                a->birth_year = tmp;
            }

            tmp = atoi(columns[8]);
            if(tmp < 0){
                a->purpose = 0;
            }
            else{
                a->purpose = tmp;
            }

            return 1;
        }
    }

    return 0;
}
