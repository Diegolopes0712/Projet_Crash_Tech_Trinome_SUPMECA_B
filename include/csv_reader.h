#ifndef CSV_READER_H
#define CSV_READER_H

#include <stdio.h>
#include <stdint.h>

#define VEHICLE_ID_SIZE 16

typedef struct{       //structure représentant les différents info sur la victime
  uint64_t collision_id;
  uint16_t year;
  uint16_t birth_year;
  uint8_t location;
  uint8_t user_type;
  uint8_t severity;
  uint8_t gender;
  uint8_t purpose;
  char vehicle_id[VEHICLE_ID_SIZE];
}Victim;

int victim_age(Victim a);
FILE *open_csv(const char *filepath);
int read_next_victim(FILE *f, Victim *a);

#endif
