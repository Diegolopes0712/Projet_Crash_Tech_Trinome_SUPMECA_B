#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdint.h>
#include "csv_reader.h"

typedef struct VictimChainon{
    int user_type;             //type d'usager
    int gender;                //genre
    int age;                   //age
    int severity;              //type blessure
    struct VictimChainon* suivant;  
}VictimChainon;                    //chainon d'une victime


typedef struct VehicleChainon{
    char vehicle_id[16];                  //identifiant du véhicule
    int purpose;                        //lieu
    VictimChainon* victims;             // liste chainée de victime
    struct VehicleChainon* suivant;
}VehicleChainon;                      //chainon d'un véhicule


typedef struct Noeud{
    uint64_t key;                 //year + collision_id
    int year;                       
    uint64_t collision_id;
    int fe;                      //facteur d'équilibre
    VehicleChainon* vehicles; 
    struct Noeud* gauche;
    struct Noeud* droite;
}Noeud;                    //noeud d'un arbre avl

uint64_t make_key(int year, uint64_t collision_id);
Noeud* creerArbre(int year, uint64_t collision_id);
int hauteur(Noeud* a);
void miseAJourFE(Noeud* a);
Noeud* rotationDroite(Noeud* y);
Noeud* rotationGauche(Noeud* x);
Noeud* rotationGaucheDroite(Noeud* a);
Noeud* rotationDroiteGauche(Noeud* a);
Noeud* equilibrerAVL(Noeud* a);
Noeud* insertionAVL(Noeud* a, int year, uint64_t collision_id, int* h);
Noeud* rechercheAVL(Noeud* a, int year, uint64_t collision_id);
VehicleChainon* AddVehicle(Noeud* a, char* vehicle_id, int purpose);
void addVictimToVehicle(VehicleChainon* a, int user_type, int gender, int age, int severity);
void afficherAccident(Noeud* a);
void consulterAccident(Noeud* racine);
void libererVictimes(VictimChainon* vic);
void libererVehicules(VehicleChainon* v);
void libererArbre(Noeud* a);
Noeud* crash_data(FILE* file, Noeud* racine, int* h);

#endif
