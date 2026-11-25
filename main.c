#include"AGE_DATA.h"

int main(int argc, char* argv[]){
      if(strcmp(argv[1], "YEAR_DATA") == 0) {
        printf(" \n Mode YEAR_DATA sélectionné ! \n ");
      }
      else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf(" \n ======= Mode AGE_DATA sélectionné ! ======= \n ");
        Chainon* pliste = NULL;
        pliste = ajouterVictime(pliste, 40, 1, 1);
        pliste = ajouterVictime(pliste, 18, 2, 2);
        pliste = ajouterVictime(pliste, 25, 1, 3);
        pliste = ajouterVictime(pliste, 40, 2, 1);
        printf("Toutes les victimes : %d\n", totalVictimesFiltrees(pliste, 0, 0));
        printf("Hommes : %d\n", totalVictimesFiltrees(pliste, 1, 0));
        printf("Femmes : %d\n", totalVictimesFiltrees(pliste, 2, 0));
        printf("Conducteurs : %d\n", totalVictimesFiltrees(pliste, 0, 1));
        printf("Femmes conductrices : %d\n", totalVictimesFiltrees(pliste, 2, 1));
        printf("Femmes pietonnes : %d\n", totalVictimesFiltrees(pliste, 2, 3));
        LibererListe(pliste);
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
