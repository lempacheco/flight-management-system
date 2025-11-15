#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/reservas.h"

typedef struct reservation_manager ReservationManager;

ReservationManager* create_reservation_manager();
void add_reservation(ReservationManager*, Reservation*);
void destroy_reservation_manager(ReservationManager*);

#endif