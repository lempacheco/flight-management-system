#ifndef RESERVATIONLOADER_H
#define RESERVATIONLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/reservas.h"
#include "../validations/utils_validation.h"
#include "../validations/reservation_validation.h"
#include "../validations/passenger_validation.h"
#include "../models/voos.h"

GHashTable* reservation_ht_new();
void add_reservation(GHashTable*, Reservation*);
int validate_reservation(char **, int , GHashTable*, GHashTable*);
void construct_reservation(char **, GHashTable*, GHashTable*, GHashTable*, FILE*, int);

#endif
