#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/reservas.h"

GHashTable* reservation_ht_new();
void add_reservation(GHashTable*, Reservation*);

#endif