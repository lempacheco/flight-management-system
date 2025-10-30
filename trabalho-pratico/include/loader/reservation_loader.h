#ifndef RESERVATIONLOADER_H
#define RESERVATIONLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/reservas.h"
#include "../validations/validacoes.h"

GHashTable* reservation_ht_new();
void add_reservation(GHashTable*, Reservation*);
void construct_reservation(char **, GHashTable*, FILE*, int);

#endif
