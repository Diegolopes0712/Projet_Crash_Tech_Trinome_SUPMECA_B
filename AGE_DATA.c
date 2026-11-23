#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Chainon {
        int age;
        int hc, hp, hpt;
        int fc, fp, fpt;
        struct Chainon* suivant;
}Chainon;

Chainon* creerChainon(int age){
          Chainon* nouveau = malloc(sizeof(Chainon));
          if (nouveau == NULL) {
             printf(" \n Allocation échouée ! \n ");
             exit(1);
          }
          nouveau->age = age;
          nouveau->hc = nouveau->hp = nouveau->hpt = 0;
          nouveau->fc = nouveau->fp = nouveau->fpt = 0;
          nouveau->suivant = NULL;
          return nouveau;
}

Chainon* rechercherAge(Chainon* pliste, int age){
         Chainon* p1 = pliste;
         while(p1!=NULL){
              if(p1->age==age){
                return p1;
              }
              p1=p1->suivant;
         }
         return NULL;
}

void mettreAJourStatistiques(Chainon *resultat, int gender, int user_type){
    if (gender == 1 && user_type == 1) {
        resultat->hc++;
    }
    else if (gender == 1 && user_type == 2) {
        resultat->hp++;
    }
    else if (gender == 1 && user_type == 3) {
        resultat->hpt++;
    }
    else if (gender == 2 && user_type == 1) {
        resultat->fc++;
    }
    else if (gender == 2 && user_type == 2) {
        resultat->fp++;
    }
    else if (gender == 2 && user_type == 3) {
        resultat->fpt++;
    }
}

Chainon* ajouterVictime(Chainon* pliste, int age, int gender, int user_type){
         Chainon* precedent = NULL;
         Chainon* p1 = pliste;
         while(p1!=NULL && p1->age < age){
              precedent=p1;
              p1=p1->suivant;
         }
         if(p1!=NULL && p1->age == age){
           mettreAJourStatistiques(p1,gender,user_type);
           return pliste;
         }
         Chainon* nouveau = creerChainon(age);
         if(nouveau==NULL){
           return pliste;
         }
         mettreAJourStatistiques(nouveau,gender,user_type);
         if(precedent==NULL){
           nouveau->suivant=pliste;
           pliste=nouveau;
         }
         else{
           nouveau->suivant=p1;
           precedent->suivant=nouveau;
         }
         return pliste;
}

void afficherStatistiques(Chainon* pliste){
     Chainon* p1 = pliste;
     while(p1!=NULL){
          printf(" \n Âge : %d \n ",p1->age);
          printf(" \n Nombre d'hommes conducteurs : %d \n ",p1->hc);
          printf(" \n Nombre d'hommes passagers : %d \n ",p1->hp);
          printf(" \n Nombre d'hommes piétons : %d \n ",p1->hpt);
          printf(" \n Nombre de femmes conductrices : %d \n ",p1->fc);
          printf(" \n Nombre de femmes passagères : %d \n ", p1->fp);
          printf(" \n Nombre de femmes piétonnes : %d \n ",p1->fpt);
          p1=p1->suivant;
     }
}

void LibererListe(Chainon* pliste){
     Chainon* p1 = pliste;
     while(p1!=NULL){
          Chainon* suivant = p1->suivant;
          free(p1);
          p1=suivant;
     }
}

int totalVictimes(Chainon* p1){
    return p1->hc + p1->hp + p1->hpt
         + p1->fc + p1->fp + p1->fpt;
}

int totalHommes(Chainon* p1){
    return p1->hc + p1->hp + p1->hpt;
}

int totalFemmes(Chainon* p1){
    return p1->fc + p1->fp + p1->fpt;
}

float calculerPourcentage(int nombre, int total){
      if(total==0){
        return 0.0;
      }
      return ((float)nombre/total)*100;
}

int totalVictimesListe(Chainon* pliste){
    int total = 0;
    Chainon* p1 = pliste;
    while(p1!=NULL){
         total+=totalVictimes(p1);
         p1=p1->suivant;
    }
    return total;
}

void afficherPourcentagesAges(Chainon* pliste){
     int totalGeneral = totalVictimesListe(pliste);
     Chainon* p1 = pliste;
     while(p1!=NULL){
          int victimesAge=totalVictimes(p1);
          float pourcentageAge = calculerPourcentage(victimesAge, totalGeneral);
          printf(" \n Âge : %d - Pourcentage des victimes : %.2f %% \n ", p1->age, pourcentageAge);
          p1=p1->suivant;
     }
}

int main(int argc, char* argv[]){
    Chainon* pliste = NULL;
    pliste = ajouterVictime(pliste, 40, 1, 1);
    pliste = ajouterVictime(pliste, 18, 2, 2);
    pliste = ajouterVictime(pliste, 25, 1, 3);
    pliste = ajouterVictime(pliste, 40, 2, 1);
    afficherStatistiques(pliste);
    LibererListe(pliste);
    pliste=NULL;
    return 0;
}
    
    
    
    
         


