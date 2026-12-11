#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include <stdio.h>
#include <stdint.h>

#define START_YEAR 2005
#define END_YEAR 2024
#define NB_YEARS 20

typedef enum{                               //etat de la victime
    UNHURT = 1,
    KILLED = 2,
    SERIOUS = 3,
    LIGHT = 4
}Severity;

typedef struct IdNode{                      //noeud avl stockant les collision_id deja vus sur l'annee
    uint64_t collision_id;
    int bf;                                 //facteur d'equilibre
    struct IdNode* left;
    struct IdNode* right;
}IdNode;

typedef struct{                             //regroupe les stats d'une annee
    int accidents;
    int unhurt;
    int killed;
    int serious;
    int light;
    IdNode* IDseen;                         //racine de l'AVL des collision_id de l'annee
}YearData;

void init_years(YearData years[], int nb_years);
void free_years(YearData years[], int nb_years);
int register_collision(YearData* year_data, uint64_t collision_id);
void update_severity(YearData* year_data, int severity);
void year_menu(YearData years[], int nb_years);
int year_choice2_value(YearData a, int choice2);
void bonus_year_data(YearData years[], int nb_years);
int year_data(FILE* file);

#endif
