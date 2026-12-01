#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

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

int ageMoinsRepresente(Chainon* pliste){
    if(pliste==NULL){
      return -1;
    }
    Chainon* p1 = pliste;
    int minVictimes = totalVictimes(p1);
    int ageMin = p1->age;
    p1=p1->suivant;
    while(p1!=NULL){
         if(totalVictimes(p1)<minVictimes){
           minVictimes = totalVictimes(p1);
           ageMin = p1->age;
         }
         p1=p1->suivant;
    }
    return ageMin;
}

int ageMinimum(Chainon* pliste){
    if(pliste==NULL){
      return -1;
    }
    return pliste->age;
}

int ageMaximum(Chainon* pliste){
    if(pliste==NULL){
      return -1;
    }
    Chainon* p1 = pliste;
    while(p1->suivant!=NULL){
         p1=p1->suivant;
    }
    return p1->age;
}

float ecartTypeAge(Chainon* pliste){
      int total = totalVictimesListe(pliste);
      float moyenne = ageMoyen(pliste);
      if(total==0){
        return -1.0;
      }
      Chainon* p1 = pliste;
      float somme = 0.0;
      while(p1!=NULL){
           float ecart = moyenne - p1->age;
           somme += (ecart*ecart)*totalVictimes(p1);
           p1=p1->suivant;
      }
      float variance = somme/(float)total;
      return sqrtf(variance);
}

int amplitudeAge(Chainon* pliste){
    if(pliste==NULL){
      return -1;
    }
    return ageMaximum(pliste) - ageMinimum(pliste);
}
int nombreAgesDistincts(Chainon* pliste){
    if(pliste==NULL){
      return 0;
    }
    Chainon* p1 = pliste;
    int compteur = 0;
    while(p1!=NULL){
         compteur += 1;
         p1=p1->suivant;
    }
    return compteur;
}

int totalHommesListe(Chainon* pliste){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         total += totalHommes(p1);
         p1=p1->suivant;
    }
    return total;
}

int totalFemmesListe(Chainon* pliste){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         total += totalFemmes(p1);
         p1=p1->suivant;
    }
    return total;
}

int totalConducteursListe(Chainon* pliste){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         total += totalConducteurs(p1);
         p1=p1->suivant;
    }
    return total;
}

int totalPassagersListe(Chainon* pliste){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         total += totalPassagers(p1);
         p1=p1->suivant;
    }
    return total;
}

int totalPietonsListe(Chainon* pliste){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         total += totalPietons(p1);
         p1=p1->suivant;
    }
    return total;
}

void afficherStatistiquesGlobales(Chainon* pliste){
     int total = totalVictimesListe(pliste);
     int hommes = totalHommesListe(pliste);
     int femmes = totalFemmesListe(pliste);
     int conducteurs = totalConducteursListe(pliste);
     int passagers = totalPassagersListe(pliste);
     int pietons = totalPietonsListe(pliste);
     float pourcentageHommes = calculerPourcentage(hommes,total);
     float pourcentageFemmes = calculerPourcentage(femmes,total);
     float pourcentageConducteurs = calculerPourcentage(conducteurs,total);
     float pourcentagePassagers = calculerPourcentage(passagers,total);
     float pourcentagePietons = calculerPourcentage(pietons,total);
     printf(" \n ========== STATISTIQUES GLOBALES ========== \n ");
     printf(" \n Nombre total de victimes : %d \n ",total);
     printf(" \n Repartition par sexe : \n ");
     printf("Hommes : %d (%.2f %%) \n ",hommes,pourcentageHommes);
     printf("Femmes : %d (%.2f %%) \n ",femmes,pourcentageFemmes);
     printf(" \n Repartition par type d'usager : \n ");
     printf("Conducteurs : %d (%.2f %%) \n ",conducteurs,pourcentageConducteurs);
     printf("Passagers : %d (%.2f %%) \n ",passagers,pourcentagePassagers);
     printf("Pietons : %d (%.2f %%) \n ",pietons,pourcentagePietons);
     printf(" \n =========================================== \n ");
}

void afficherBilanAge(Chainon* pliste){
     int total = totalVictimesListe(pliste);
     int agesDistincts = nombreAgesDistincts(pliste);
     int ageMin = ageMinimum(pliste);
     int ageMax = ageMaximum(pliste);
     int amplitude = amplitudeAge(pliste);
     float moyenne = ageMoyen(pliste);
     float mediane = ageMedian(pliste);
     float ecartType = ecartTypeAge(pliste);
     int ageplus = agePlusRepresente(pliste);
     int agemoins = ageMoinsRepresente(pliste);
     printf(" \n ============== BILAN AGE_DATA ============== \n ");
     printf(" \n Nombre total de victimes : %d \n ",total);
     printf("Nombre d'ages distincts : %d \n ",agesDistincts);
     printf(" \n Age minimum : %d ans \n ",ageMin);
     printf("Age maximum : %d ans \n ",ageMax);
     printf("Amplitude des ages : %d ans \n ",amplitude);
     printf(" \n Age moyen : %.2f ans \n ",moyenne);
     printf("Age median : %.2f ans \n ",mediane);
     printf("Ecart-Type : %.2f ans \n ",ecartType);
     printf(" \n Age le plus represente : %d ans \n ",ageplus);
     printf("Age le moins represente : %d ans \n ",agemoins);
     printf(" \n ============================================= \n ");
}

void afficherPyramideAges(Chainon* pliste){
     int total = totalVictimesListe(pliste);
     if(total==0){
       printf(" \n Aucune victime a analyser. \n ");
       return;
     }
     Chainon* p1 =pliste;
     printf(" \n ============== PYRAMIDE DES AGES ============== \n \n ");
     while(p1!=NULL){
          int victimes = totalVictimes(p1);
          float pourcentageVictimes = calculerPourcentage(victimes,total);
          int nombreBarres = pourcentageVictimes/5;
          printf("%d ans | ",p1->age);
          for(int i=0; i<nombreBarres;i++){
             printf("#");
          }
          printf(" %.2f %% \n ",pourcentageVictimes);
          p1=p1->suivant;
     }
     printf(" \n =============================================== \n ");
}

int totalVictimesFiltrees(Chainon* pliste, int gender, int user_type){
    Chainon* p1 = pliste;
    int total = 0;
    while(p1!=NULL){
         if(gender==0 && user_type==0){
           total += totalVictimes(p1);
         }
         else if(gender==1 && user_type==0){
           total += totalHommes(p1);
         }
         else if(gender==2 && user_type==0){
           total += totalFemmes(p1);
         }
         else if(gender==0 && user_type==1){
           total += totalConducteurs(p1);
         }
         else if(gender==0 && user_type==2){
           total += totalPassagers(p1);
         }
         else if(gender==0 && user_type==3){
           total += totalPietons(p1);
         }
         else if(gender==1 && user_type==1){
           total += p1->hc;
         }
         else if(gender==1 && user_type==2){
           total += p1->hp;
         }
         else if(gender==1 && user_type==3){
           total += p1->hpt;
         }
         else if(gender==2 && user_type==1){
           total += p1->fc;
         }
         else if(gender==2 && user_type==2){
           total += p1->fp;
         }
         else if(gender==2 && user_type==3){
           total += p1->fpt;
         }
         p1=p1->suivant;
    }
    return total;
}

void afficherPyramideFiltree(Chainon* pliste, int gender, int user_type){
     int total = totalVictimesFiltrees(pliste,gender,user_type);
     if(total==0){
       printf(" \n Aucune victime ne correspond aux filtres selectionnes. \n "); return;
     }
     Chainon* p1 = pliste;
     printf(" \n  ========== PYRAMIDE DES AGES FILTREE ========== \n ");
     while(p1!=NULL){
          int victimes = 0;
          if(gender==0 && user_type==0){
            victimes += totalVictimes(p1);
          }
          else if(gender==1 && user_type==0){
            victimes += totalHommes(p1);
          }
          else if(gender==2 && user_type==0){
            victimes += totalFemmes(p1);
          }
          else if(gender==0 && user_type==1){
            victimes += totalConducteurs(p1);
          }
          else if(gender==0 && user_type==2){
            victimes += totalPassagers(p1);
          }
          else if(gender==0 && user_type==3){
            victimes += totalPietons(p1);
          }
          else if(gender==1 && user_type==1){
            victimes += p1->hc;
          }
          else if(gender==1 && user_type==2){
            victimes += p1->hp;
          }
          else if(gender==1 && user_type==3){
            victimes += p1->hpt;
          }
          else if(gender==2 && user_type==1){
            victimes += p1->fc;
          }
          else if(gender==2 && user_type==2){
            victimes += p1->fp;
          }
          else if(gender==2 && user_type==3){
            victimes += p1->fpt;
          }
          float pourcentageVictimes = calculerPourcentage(victimes,total);
          int nombreBarres = pourcentageVictimes/5;
          printf(" %d ans | ",p1->age);
          for(int i=0;i<nombreBarres;i++){
             printf("#");
          }
          printf(" %.2f %% \n ",pourcentageVictimes);
          p1=p1->suivant;
     }
     printf(" =============================================== \n \n ");
}

void menuAgeData(Chainon* pliste){
     int choix;
     int gender;
     int user_type;
     do{
       printf(" \n ========== AGE_DATA ========== \n ");
       printf(" 1. Afficher les statistiques globales \n ");
       printf(" 2. Afficher le bilan des ages \n ");
       printf(" 3. Afficher la pyramide des ages \n ");
       printf(" 4. Afficher les statistiques par genre et par age \n ");
       printf(" 5. Afficher les statistiques par type d'usager et par age \n ");
       printf(" 6. Afficher la pyramide des ages filtree \n ");
       printf(" 0. Quitter \n ");
       printf(" \n Votre choix : ");
       scanf("%d",&choix);
       if(scanf("%d",&choix) != 1){
         int c;
         c = getchar();
         while(c!=EOF && c!='\n'){
              c = getchar();
              if(c==EOF){
                return;
              }
              printf(" \n Mauvaise saisie ! \n ");
              choix = -1;
              continue;
         }
       }
       switch(choix){
             case 1: 
                  afficherStatistiquesGlobales(pliste);
                  break;
             case 2:
                  afficherBilanAge(pliste);
                  break;
             case 3:
                  afficherPyramideAges(pliste);
                  break;
             case 4:
                  afficherPourcentagesSexes(pliste);
                  break;
             case 5:
                  afficherPourcentagesUsagers(pliste);
                  break;
             case 0:
                  printf(" \n Fermeture du menu AGE_DATA \n ");
                  break;
             case 6:
                  printf(" \n ========== SELECTION DU GENRE ========== \n ");
                  printf(" 0. Tous les genres \n ");
                  printf(" 1. Hommes \n ");
                  printf(" 2. Femmes \n ");
                  printf("  \n Votre choix : \n ");
                  scanf("%d",&gender);
                  printf(" \n ========== SELECTION DU TYPE D'USAGER ========== \n ");
                  printf(" 0. Tous les usagers \n ");
                  printf(" 1. Conducteurs \n ");
                  printf(" 2. Passagers \n ");
                  printf(" 3. Pietons \n ");
                  printf("  \n Votre choix : \n ");
                  scanf("%d",&user_type);
                  if((gender<0 || gender>2) || (user_type<0 || user_type>3)){
                  printf(" \n Filtres invalides. Veuillez reessayer. \n ");
                  break;
                  }
                  afficherPyramideFiltree(pliste,gender,user_type);
                  break;
             default:
                  printf(" \n Choix invalide. Veuillez reessayer. \n ");
                  break;
         
       }while(choix!=0);

int main(int argc, char* argv[]){
    Chainon* pliste = NULL;
    pliste = ajouterVictime(pliste, 40, 1, 1);
    pliste = ajouterVictime(pliste, 18, 2, 2);
    pliste = ajouterVictime(pliste, 25, 1, 3);
    pliste = ajouterVictime(pliste, 40, 2, 1);
    afficherPyramideFiltree(pliste,2,0);
    afficherPyramideFiltree(pliste,0,0);
    afficherPyramideFiltree(pliste,1,0);
    afficherPyramideFiltree(pliste,0,1);
    afficherPyramideFiltree(pliste,2,2);
    afficherPyramideFiltree(pliste,2,3);
    LibererListe(pliste);
    pliste=NULL;
    return 0;
}
    
    
    
    
         


