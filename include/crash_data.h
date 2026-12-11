#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include <stdio.h>
#include <stdint.h>
#include "csv_reader.h"

typedef struct VictimNode{
    int user_type;             //type d'usager
    int gender;                //genre
    int age;                   //age
    int severity;              //type blessure
    struct VictimNode* next;  
}VictimNode;                    //chainon d'une victime


typedef struct VehicleNode{
    char vehicle_id[16];                  //identifiant du véhicule
    int purpose;                        //lieu
    VictimNode* victims;             // liste chainée de victime
    struct VehicleNode* next;
}VehicleNode;                      //chainon d'un véhicule


typedef struct Node{
    uint64_t key;                 //year + collision_id
    int year;                       
    uint64_t collision_id;
    int bf;                      //facteur d'équilibre
    VehicleNode* vehicles; 
    struct Node* left;
    struct Node* right;
}Node;                    //noeud d'un arbre avl

uint64_t make_key(int year, uint64_t collision_id);
Node* createTree(int year, uint64_t collision_id);
int height(Node* node);
void updateBF(Node* node);
Node* rotateRight(Node* y);
Node* rotateLeft(Node* x);
Node* rotateLeftRight(Node* node);
Node* rotateRightLeft(Node* node);
Node* balanceAVL(Node* node);
Node* insertAVL(Node* node, int year, uint64_t collision_id, int* h);
Node* searchAVL(Node* node, int year, uint64_t collision_id);
VehicleNode* AddVehicle(Node* node, char* vehicle_id, int purpose);
void addVictimToVehicle(VehicleNode* vehicle, int user_type, int gender, int age, int severity);
void displayCrash(Node* crash);
void lookupCrash(Node* root);
void freeVictims(VictimNode* victims);
void freeVehicles(VehicleNode* vehicles);
void freeTree(Node* node);
Node* crash_data(FILE* file, Node* root, int* h);

#endif
