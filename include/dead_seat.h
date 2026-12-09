#ifndef DEAD_SEAT_H
#define DEAD_SEAT_H

#include <stdio.h>

#define SEVERITY_KILLED 2   //valeur de la colonne severity pour une personne decedee 
#define FRONT_PASSENGER 2   //valeur de la colonne location pour la place passager avant

int dead_seat(FILE* file);

#endif
