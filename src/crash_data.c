#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "csv_reader.h"
#include "crash_data.h"


uint64_t make_key(int year, uint64_t collision_id){  //calcul la clef unique d'un accident
    uint64_t k;
    uint64_t tmp_year = year;

    k = (tmp_year * 1000000000ULL) + collision_id;   
    return k;
}


Node* createTree(int year, uint64_t collision_id){   //cree larbre a partir de la clef 
    Node* new_node;
    new_node = malloc(sizeof(Node));
    if(new_node == NULL){
        return NULL;
    }
    new_node->key = make_key(year, collision_id);
    new_node->year = year;
    new_node->collision_id = collision_id;
    new_node->bf = 0;
    new_node->vehicles = NULL;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

int height(Node* node){    //calcul la hauteur d'un noeud
    int lh;
    int rh;
    if(node == NULL){
        return 0;
    }
    lh = height(node->left);
    rh = height(node->right);
    if(lh > rh){
        return 1 + lh;
    }
    else{
        return 1 + rh;
    }
}

void updateBF(Node* node){     //met a jour le facteur d'équilibre d'un noeud
    if(node != NULL){
        node->bf = height(node->left) - height(node->right);
    }
}

Node* rotateRight(Node* y){  //rotation a droite si desequilibre gauche
    Node* x;
    Node* t;

    if(y == NULL || y->left == NULL){
        return y;
    }

    x = y->left;
    t = x->right;

    x->right = y;
    y->left = t;

    updateBF(y);
    updateBF(x);

    return x;
}

Node* rotateLeft(Node* x){   //rotation a gauche si desiquilibre a droite
    Node* y;
    Node* t;

    if(x == NULL || x->right == NULL){
        return x;
    }

    y = x->right;
    t = y->left;

    y->left = x;
    x->right = t;

    updateBF(x);
    updateBF(y);

    return y;
}

Node* rotateLeftRight(Node* node){       //double rotation gauche-droite le fils gauche penche a droite
    if(node == NULL || node->left == NULL){
        return node;
    }
    node->left = rotateLeft(node->left);
    return rotateRight(node);
}

Node* rotateRightLeft(Node* node){     //double rotation droite-gauche le fils droit penche a gauche
    if(node == NULL || node->right == NULL){
        return node;
    }
    node->right = rotateRight(node->right);
    return rotateLeft(node);
}

Node* balanceAVL(Node* node){      //equilibre l'avl a partir des rotations
    if(node == NULL){
        return NULL;
    }
    if(node->bf >= 2 && node->left != NULL){
        if(node->left->bf >= 0){
            return rotateRight(node);
        }
        else{
            return rotateLeftRight(node);
        }
    }
    if(node->bf <= -2 && node->right != NULL){
        if(node->right->bf <= 0){
            return rotateLeft(node);
        }
        else{
            return rotateRightLeft(node);
        }
    }
    return node;
}

Node* insertAVL(Node* node, int year, uint64_t collision_id, int* h){          //insert un noeud dans l'avl
    uint64_t key;
    key = make_key(year, collision_id);

    if(node == NULL){
        *h = 1;
        return createTree(year, collision_id);
    }
        
    else if(key < node->key){
    node->left = insertAVL(node->left, year, collision_id, h);    // gauche fe augmente
    }
        
    else if(key > node->key){
    node->right = insertAVL(node->right, year, collision_id, h);  // droite fe diminue
    *h = -(*h);         
    }
        
    else{
        *h = 0;
        return node;
    }

    if(*h != 0){
        node->bf = node->bf + *h;
        if(node->bf >= 2 || node->bf <= -2){
            node = balanceAVL(node);
            *h = 0;
        }
        else if(node->bf == 0){
            *h = 0;
        }
        else{
            *h = 1;
        }
    }

    return node;
}

Node* searchAVL(Node* node, int year, uint64_t collision_id){       //cherche une clé dans un avl
    uint64_t key;
    key = make_key(year, collision_id);

    if(node == NULL){
        return NULL;
    }
    if(key < node->key){
        return searchAVL(node->left, year, collision_id);
    }
    else if(key > node->key){
        return searchAVL(node->right, year, collision_id);
    }
    else{
        return node;
    }
}


VehicleNode* AddVehicle(Node* node, char* vehicle_id, int purpose){    //cherche un véhicule dans l'accident, ou l'ajoute en début de liste
    VehicleNode* curr;
    VehicleNode* new_vehicle;

    if(node == NULL){
        return NULL;
    }

    curr = node->vehicles;
    while(curr != NULL){
        if(strcmp(curr->vehicle_id, vehicle_id) == 0){
            return curr;
        }
        curr = curr->next;
    }

    new_vehicle = malloc(sizeof(VehicleNode));
    if(new_vehicle == NULL){
        return NULL;
    }

    strcpy(new_vehicle->vehicle_id, vehicle_id);
    new_vehicle->purpose = purpose;
    new_vehicle->victims = NULL;
    new_vehicle->next = node->vehicles;
    node->vehicles = new_vehicle;

    return new_vehicle;
}

void addVictimToVehicle(VehicleNode* vehicle, int user_type, int gender, int age, int severity){    //ajoute une victime en tete de la liste des victimes du véhicule
    VictimNode* new_victim;

    if(vehicle == NULL){
        return;
    }

    new_victim = malloc(sizeof(VictimNode));
    if(new_victim == NULL){
        return;
    }

    new_victim->user_type = user_type;
    new_victim->gender = gender;
    new_victim->age = age;
    new_victim->severity = severity;
    new_victim->next = vehicle->victims;
    vehicle->victims = new_victim;
}

void displayCrash(Node* crash){      //affiche tout les véhicules avec leurs victimes d'un accident
    VehicleNode* veh;
    VictimNode* vic;

    if(crash == NULL){
        printf("Accident non trouve.\n");
        return;
    }

    printf("Accident %d (id: %llu) \n", crash->year, (unsigned long long)crash->collision_id);

    veh = crash->vehicles;
    if(veh == NULL){
        printf("Aucun vehicule.\n");
        return;
    }

    while(veh != NULL){
        printf("Vehicule %s (purpose: %d)\n", veh->vehicle_id, veh->purpose);

        vic = veh->victims;
        while(vic != NULL){
            printf("  Victime -> type : %d, genre: %d, age: %d, gravite: %d\n", vic->user_type, vic->gender, vic->age, vic->severity);
            vic = vic->next;
        }

        veh = veh->next;
    }
}

void lookupCrash(Node* root){    // demande annee et id puis affiche la fiche de l'accident
    int year;
    unsigned long long temp_id;
    uint64_t collision_id;
    Node* found;

    printf("Entrez l'annee de l'accident : \n ");
    if(scanf("%d", &year) != 1){
        int c;
        while((c = getchar()) != '\n' && c != EOF){
        }
        printf("Saisie invalide.\n");
        return;
    }

    printf("Entrez le collision_id : \n ");
    if(scanf("%llu", &temp_id) != 1){
        int c;
        while((c = getchar()) != '\n' && c != EOF){
        }
        printf("Saisie invalide.\n");
        return;
    }
    collision_id = temp_id;

    found = searchAVL(root, year, collision_id);
    displayCrash(found);
}


void freeVictims(VictimNode* victims){    // libere la liste des victimes d'un vehicule
    VictimNode* tmp;

    while(victims != NULL){
        tmp = victims;
        victims = victims->next;
        free(tmp);
    }
}

void freeVehicles(VehicleNode* vehicles){    // libere tous les vehicules et leurs victimes
    VehicleNode* tmp;

    while(vehicles != NULL){
        tmp = vehicles;
        vehicles = vehicles->next;
        freeVictims(tmp->victims);
        free(tmp);
    }
}

void freeTree(Node* node){    // libere recursivement l'arbre AVL et ses donnees
    if(node == NULL){
        return;
    }

    freeTree(node->left);
    freeTree(node->right);
    freeVehicles(node->vehicles);
    free(node);
}


Node* crash_data(FILE* file, Node* root, int* h){      //lit tout les fichiers et range chaque victime dans son accident et son vehicule
    Victim v;
    int status;
    int age;
    Node* crash;
    VehicleNode* veh;

    if(file == NULL){
        return root;
    }

    status = read_next_victim(file, &v);
    while(status == 1){
        age = victim_age(v);

        root = insertAVL(root, v.year, v.collision_id, h);
        crash = searchAVL(root, v.year, v.collision_id);

        if(crash != NULL){
            veh = AddVehicle(crash, v.vehicle_id, v.purpose);
            addVictimToVehicle(veh, v.user_type, v.gender, age, v.severity);
        }

        status = read_next_victim(file, &v);
    }

    if(status == -1){
        printf("Erreur de lecture dans le fichier CSV \n");
    }

    return root;
}
