#include "dead_seat.h"
#include "AGE_DATA.h"
#include "year_data.h"
#include "crash_data.h"
#include "csv_reader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Nombre d'arguments incorrect !\n");
        printf("Utilisation : ./crashTech MODE fichier.csv\n");
        return EXIT_FAILURE;
    }
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        printf("\n=== Mode YEAR_DATA ===\n");
        FILE* file = open_csv(argv[2]);
        if (file == NULL) return EXIT_FAILURE;
        int status = year_data(file);
        if (ferror(file)) status = 1;
        fclose(file);
        if (status != 0) {
            printf("Erreur pendant le traitement YEAR_DATA.\n");
            return EXIT_FAILURE;
        }
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf("\n=== Mode AGE_DATA ===\n");
        AgeNode* head = loadAgeData(argv[2]);
        if (head == NULL) {
            printf("Impossible de charger les donnees AGE_DATA.\n");
            return EXIT_FAILURE;
        }
        ageDataMenu(head);
        freeList(head);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf("\n=== Mode CRASH_DATA ===\n");
        FILE* file = open_csv(argv[2]);
        if (file == NULL) return EXIT_FAILURE;
        int heightChange = 0;
        Node* root = crash_data(file, NULL, &heightChange);
        int status = ferror(file);
        fclose(file);
        if (root == NULL || status) {
            printf("Impossible de charger les donnees CRASH_DATA.\n");
            freeTree(root);
            return EXIT_FAILURE;
        }
        lookupCrash(root);
        freeTree(root);
    } else if (strcmp(argv[1], "DEAD_SEAT") == 0) {
        printf("\n=== Mode DEAD_SEAT ===\n");
        FILE* file = open_csv(argv[2]);
        if (file == NULL) return EXIT_FAILURE;
        int status = dead_seat(file);
        if (ferror(file)) status = 1;
        fclose(file);
        if (status != 0) {
            printf("Erreur pendant le traitement DEAD_SEAT.\n");
            return EXIT_FAILURE;
        }
    } else {
        printf("Mode non reconnu !\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
