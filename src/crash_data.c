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


Noeud* creerArbre(int year, uint64_t collision_id){   //cree larbre a partir de la clef 
    Noeud* nouveau;
    nouveau = malloc(sizeof(Noeud));
    if(nouveau == NULL){
        return NULL;
    }
    nouveau->key = make_key(year, collision_id);
    nouveau->year = year;
    nouveau->collision_id = collision_id;
    nouveau->fe = 0;
    nouveau->vehicles = NULL;
    nouveau->gauche = NULL;
    nouveau->droite = NULL;
    return nouveau;
}

int hauteur(Noeud* a){    //calcul la hauteur d'un noeud
    int hg;
    int hd;
    if(a == NULL){
        return 0;
    }
    hg = hauteur(a->gauche);
    hd = hauteur(a->droite);
    if(hg > hd){
        return 1 + hg;
    }
    else{
        return 1 + hd;
    }
}

void miseAJourFE(Noeud* a){     //met a jour le facteur d'équilibre d'un noeud
    if(a != NULL){
        a->fe = hauteur(a->gauche) - hauteur(a->droite);
    }
}

Noeud* rotationDroite(Noeud* y){  //rotation a droite si desequilibre gauche
    Noeud* x;
    Noeud* t;

    if(y == NULL || y->gauche == NULL){
        return y;
    }

    x = y->gauche;
    t = x->droite;

    x->droite = y;
    y->gauche = t;

    miseAJourFE(y);
    miseAJourFE(x);

    return x;
}

Noeud* rotationGauche(Noeud* x){   //rotation a gauche si desiquilibre a droite
    Noeud* y;
    Noeud* t;

    if(x == NULL || x->droite == NULL){
        return x;
    }

    y = x->droite;
    t = y->gauche;

    y->gauche = x;
    x->droite = t;

    miseAJourFE(x);
    miseAJourFE(y);

    return y;
}

Noeud* rotationGaucheDroite(Noeud* a){       //double rotation droite si desequilibre a gauche du fils droit
    if(a == NULL || a->gauche == NULL){
        return a;
    }
    a->gauche = rotationGauche(a->gauche);
    return rotationDroite(a);
}

Noeud* rotationDroiteGauche(Noeud* a){     //double rotation gauche si déséquilibre a droite du fils gauche
    if(a == NULL || a->droite == NULL){
        return a;
    }
    a->droite = rotationDroite(a->droite);
    return rotationGauche(a);
}

Noeud* equilibrerAVL(Noeud* a){      //equilibre l'avl a partir des rotations
    if(a == NULL){
        return NULL;
    }
    if(a->fe >= 2 && a->gauche != NULL){
        if(a->gauche->fe >= 0){
            return rotationDroite(a);
        }
        else{
            return rotationGaucheDroite(a);
        }
    }
    if(a->fe <= -2 && a->droite != NULL){
        if(a->droite->fe <= 0){
            return rotationGauche(a);
        }
        else{
            return rotationDroiteGauche(a);
        }
    }
    return a;
}

Noeud* insertionAVL(Noeud* a, int year, uint64_t collision_id, int* h){          //insert un noeud dans l'avl
    uint64_t key;
    key = make_key(year, collision_id);

    if(a == NULL){
        *h = 1;
        return creerArbre(year, collision_id);
    }
        
    else if(key < a->key){
    a->gauche = insertionAVL(a->gauche, year, collision_id, h);    // gauche fe augmente
    }
        
    else if(key > a->key){
    a->droite = insertionAVL(a->droite, year, collision_id, h);  // droite fe diminue
    *h = -(*h);         
    }
        
    else{
        *h = 0;
        return a;
    }

    if(*h != 0){
        a->fe = a->fe + *h;
        if(a->fe >= 2 || a->fe <= -2){
            a = equilibrerAVL(a);
            *h = 0;
        }
        else if(a->fe == 0){
            *h = 0;
        }
        else{
            *h = 1;
        }
    }

    return a;
}

Noeud* rechercheAVL(Noeud* a, int year, uint64_t collision_id){       //cherche une clé dans un avl
    uint64_t key;
    key = make_key(year, collision_id);

    if(a == NULL){
        return NULL;
    }
    if(key < a->key){
        return rechercheAVL(a->gauche, year, collision_id);
    }
    else if(key > a->key){
        return rechercheAVL(a->droite, year, collision_id);
    }
    else{
        return a;
    }
}


VehicleChainon* AddVehicle(Noeud* a, char* vehicle_id, int purpose){    //cherche un véhicule dans l'accident, ou l'ajoute en début de liste
    VehicleChainon* p;
    VehicleChainon* nouveau;

    if(a == NULL){
        return NULL;
    }

    p = a->vehicles;
    while(p != NULL){
        if(strcmp(p->vehicle_id, vehicle_id) == 0){
            return p;
        }
        p = p->suivant;
    }

    nouveau = malloc(sizeof(VehicleChainon));
    if(nouveau == NULL){
        return NULL;
    }

    strcpy(nouveau->vehicle_id, vehicle_id);
    nouveau->purpose = purpose;
    nouveau->victims = NULL;
    nouveau->suivant = a->vehicles;
    a->vehicles = nouveau;

    return nouveau;
}

void addVictimToVehicle(VehicleChainon* a, int user_type, int gender, int age, int severity){    //ajoute une victime en tete de la liste des victimes du véhicule
    VictimChainon* nouveau;

    if(a == NULL){
        return;
    }

    nouveau = malloc(sizeof(VictimChainon));
    if(nouveau == NULL){
        return;
    }

    nouveau->user_type = user_type;
    nouveau->gender = gender;
    nouveau->age = age;
    nouveau->severity = severity;
    nouveau->suivant = a->victims;
    a->victims = nouveau;
}

void afficherAccident(Noeud* a){      //affiche tout les véhicules avec leurs victimes d'un accident
    VehicleChainon* v;
    VictimChainon* vic;

    if(a == NULL){
        printf("Accident non trouve.\n");
        return;
    }

    printf("Accident %d (id: %llu) \n", a->year, (unsigned long long)a->collision_id);

    v = a->vehicles;
    if(v == NULL){
        printf("Aucun vehicule.\n");
        return;
    }

    while(v != NULL){
        printf("Vehicule %s (purpose: %d)\n", v->vehicle_id, v->purpose);

        vic = v->victims;
        while(vic != NULL){
            printf("  Victime -> type : %d, genre: %d, age: %d, gravite: %d\n", vic->user_type, vic->gender, vic->age, vic->severity);
            vic = vic->suivant;
        }

        v = v->suivant;
    }
}

void consulterAccident(Noeud* racine){    // demande annee et id puis affiche la fiche de l'accident
    int year;
    unsigned long long temp_id;
    uint64_t collision_id;
    Noeud* trouve;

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

    trouve = rechercheAVL(racine, year, collision_id);
    afficherAccident(trouve);
}


void libererVictimes(VictimChainon* vic){    // libere la liste des victimes d'un vehicule
    VictimChainon* tmp;

    while(vic != NULL){
        tmp = vic;
        vic = vic->suivant;
        free(tmp);
    }
}

void libererVehicules(VehicleChainon* v){    // libere tous les vehicules et leurs victimes
    VehicleChainon* tmp;

    while(v != NULL){
        tmp = v;
        v = v->suivant;
        libererVictimes(tmp->victims);
        free(tmp);
    }
}

void libererArbre(Noeud* a){    // libere recursivement l'arbre AVL et ses donnees
    if(a == NULL){
        return;
    }

    libererArbre(a->gauche);
    libererArbre(a->droite);
    libererVehicules(a->vehicles);
    free(a);
}


Noeud* crash_data(FILE* file, Noeud* racine, int* h){
    Victim v;
    int statut;
    int age;
    Noeud* crash;
    VehicleChainon* a;

    if(file == NULL){
        return racine;
    }

    statut = read_next_victim(file, &v);
    while(statut == 1){
        age = victim_age(v);

        racine = insertionAVL(racine, v.year, v.collision_id, h);
        crash = rechercheAVL(racine, v.year, v.collision_id);

        if(crash != NULL){
            a = AddVehicle(crash, v.vehicle_id, v.purpose);
            addVictimToVehicle(a, v.user_type, v.gender, age, v.severity);
        }

        statut = read_next_victim(file, &v);
    }

    if(statut == -1){
        printf("Erreur de lecture dans le fichier CSV \n");
    }

    return racine;
}
