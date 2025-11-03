#ifndef RESERVATIONLOADER_H
#define RESERVATIONLOADER_H

#include <glib.h>
#include <string.h>
#include "../models/reservas.h"
#include "../validations/validacoes.h"
#include "../models/voos.h"

GHashTable* reservation_ht_new();
void add_reservation(GHashTable*, Reservation*);
int validate_reservation(char **attributes, int size_attributes);
void construct_reservation(char **, GHashTable*, FILE*, int);

#endif
