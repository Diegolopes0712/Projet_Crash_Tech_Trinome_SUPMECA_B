#include"AGE_DATA.h"
#include"csv_reader.h"
#include<stdio.h>
#include<stdlib.h>
#include<math.h> 
#include<string.h>

int main(int argc, char* argv[]){
      if(argc != 3){
        printf(" \n Nombre d'arguments incorrect ! \n ");
        printf(" Utilisation : ./crashTech MODE fichier.csv \n ");
       return EXIT_FAILURE;
      }
      if(strcmp(argv[1], "YEAR_DATA") == 0) {
        printf(" \n Mode YEAR_DATA sélectionné ! \n ");
      }
      else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf("\n======= Mode AGE_DATA sélectionné ! ======= \n");
        Chainon* pliste = chargerAgeData(argv[2]);
        if(pliste==NULL){
          printf(" \n Impossible de charger les donnees AGE_DATA. \n ");
          return EXIT_FAILURE;
        }if(argc != 3){
    printf("\nNombre d'arguments incorrect !\n");
    printf("Utilisation : ./crashTech MODE fichier.csv\n");
    return EXIT_FAILURE;
}
        menuAgeData(pliste);
        libererListe(pliste);
        pliste=NULL;
      }
      else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf(" \n Mode CRASH_DATA sélectionné ! \n ");
      }
      else {
        printf(" \n Mode non reconnu ! \n ");
        return 1;
      }
return 0;
}
