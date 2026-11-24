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

void afficherPourcentageSexes(Chainon* pliste){
     Chainon* p1 = pliste;
     while(p1!=NULL){
          int total = totalVictimes(p1);
          int hommes = totalHommes(p1);
          int femmes = totalFemmes(p1);
          float pourcentageHommes = calculerPourcentage(hommes,total);
          float pourcentageFemmes = calculerPourcentage(femmes,total);
          printf(" \n Âge : %d | Hommes : %.2f %% | Femmes : %.2f %% \n ",p1->age,pourcentageHommes,pourcentageFemmes);
          p1=p1->suivant;
     }
}

int totalConducteurs(Chainon* p1){
    return p1->hc + p1->fc;
}

int totalPassagers(Chainon* p1){
    return p1->hp + p1->fp;
}

int totalPietons(Chainon* p1){
    return p1->hpt + p1->fpt;
}

void afficherPourcentagesUsagers(Chainon* pliste){
     Chainon* p1 = pliste;
     while(p1!=NULL){
          int total = totalVictimes(p1);
          int conducteurs = totalConducteurs(p1);
          int passagers = totalPassagers(p1);
          int pietons = totalPietons(p1);
          float pourcentageConducteurs = calculerPourcentage(conducteurs,total);
          float pourcentagePassagers = calculerPourcentage(passagers,total);
          float pourcentagePietons = calculerPourcentage(pietons,total);
          printf(" \n Âge : %d | Conducteurs : %.2f %% | Passagers : %.2f %% | Pietons : %.2f %% \n ",p1->age,pourcentageConducteurs,pourcentagePassagers,pourcentagePietons);
          p1=p1->suivant;
     }
}

int agePlusRepresente(Chainon* pliste){
    if(pliste==NULL){
      return -1;
    }
    Chainon* p1 = pliste;
    int maxVictimes = totalVictimes(p1);
    int ageMax = p1->age;
    p1=p1->suivant;
    while(p1!=NULL){
         if(totalVictimes(p1)>maxVictimes){
           maxVictimes = totalVictimes(p1);
           ageMax = p1->age;
         }
         p1=p1->suivant;
    }
    return ageMax;
}

float ageMoyen(Chainon* pliste){
      Chainon* p1 = pliste;
      int sommesAges = 0;
      int total = 0;
      while(p1!=NULL){
           sommesAges += (p1->age*totalVictimes(p1));
           total += totalVictimes(p1);
           p1 = p1->suivant;
      }
      if(total==0){
        return -1.0;
      }
      return (float)sommesAges/total;
}

float ageMedian(Chainon* pliste){
      int total = totalVictimesListe(pliste);
      if(total==0){
        return -1.0;
      }
      int position1 = 0;
      int position2 = 0;
      int position = 0;
      if(total%2==0){
        position1 = total/2;
        position2 = total/2 + 1;
      }
      else{
        int position = total/2 + 1;
      }
      Chainon* p1 = pliste;
      int cumul = 0;
      int age1 = -1;
      int age2 = -1;
      while(p1!=NULL){
           cumul += totalVictimes(p1);
           if (total % 2 == 1 && cumul >= position) {
              return p1->age;
           }
           if (total % 2 == 0 && age1 == -1 && cumul >= position1) {
              age1 = p1->age;
           }
           if (total % 2 == 0 && age2 == -1 && cumul >= position2) {
              age2 = p1->age;
              return (age1 + age2) / (float)2;
           }
           p1 = p1->suivant;
      }
      return -1.0;
}

int main(int argc, char* argv[]){
    Chainon* pliste = NULL;
    pliste = ajouterVictime(pliste, 40, 1, 1);
    pliste = ajouterVictime(pliste, 18, 2, 2);
    pliste = ajouterVictime(pliste, 25, 1, 3);
    pliste = ajouterVictime(pliste, 40, 2, 1);
    printf(" \n Âge median : %.2f ans \n ",ageMedian(pliste));
    LibererListe(pliste);
    pliste=NULL;
    return 0;
}
    
    
    
    
         


