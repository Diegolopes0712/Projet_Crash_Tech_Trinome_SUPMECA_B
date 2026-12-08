#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdint.h>

#define START_YEAR 2005
#define END_YEAR 2024
#define NB_YEARS 20

                                          //etat de la victime
typedef enum{
    UNHURT = 1,
    KILLED = 2,
    SERIOUS = 3,
    LIGHT = 4
}Severity;

                                        //pour liste chaînée qui stock les id d'accidents déjà vu
typedef struct Chainon{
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

void init_years(YearData years[], int nb_years);
void free_years(YearData years[], int nb_years);
int register_collision(YearData *year_data, uint64_t collision_id);
void update_severity(YearData *year_data, int severity);
void year_menu(YearData years[], int nb_years);
int year_data(FILE *file);
int year_choice2_value(YearData a, int choice2);
void bonus_year_data(YearData years[], int nb_years);

#endif
