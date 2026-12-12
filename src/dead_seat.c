#include <stdio.h>
#include "dead_seat.h"
#include "csv_reader.h"

int dead_seat(FILE* file){       //calcule la part des deces qui occupaient la place passager avant
    Victim current_victim;
    int read_status;
    int total_killed;
    int front_killed;
    double percentage;

    if (file == NULL){
        return 1;
    }

    total_killed = 0;
    front_killed = 0;

    while((read_status = read_next_victim(file, &current_victim)) == 1){
        if(current_victim.severity == SEVERITY_KILLED) {
            total_killed++;
            if(current_victim.location == FRONT_PASSENGER){
                front_killed++;
            }
        }
    }

    if (read_status == -1) {
        return 1;
    }

    if (total_killed == 0) {
        printf("Aucune personne decedee dans le fichier.\n");
        return 0;
    }

    percentage = (front_killed * 100.0) / total_killed;
    printf("Personnes decedees : %d\n", total_killed);
    printf("Deces a la place passager avant : %d\n", front_killed);
    printf("Pourcentage : %.2f %%\n", percentage);

    return 0;
}
