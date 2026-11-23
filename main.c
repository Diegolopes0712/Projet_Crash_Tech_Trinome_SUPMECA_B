#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(int argc, char* argv[]){
      if(strcmp(argv[1], "YEAR_DATA") == 0) {
        printf("Mode YEAR_DATA sélectionné !\n");
        yearData();
      }
      else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf("Mode AGE_DATA sélectionné !\n");
        ageData();
      }
      else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf("Mode CRASH_DATA sélectionné !\n");
        crash_Data();
      }
      else {
        printf("Mode non reconnu !\n");
        return 1;
      }
return 0;
}
