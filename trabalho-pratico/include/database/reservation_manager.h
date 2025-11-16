#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/reservation.h"

typedef struct reservationManager ReservationManager;

ReservationManager* create_reservation_manager();
void add_reservation(ReservationManager*, Reservation*);
void destroy_reservation_manager(ReservationManager*);
const Reservation* get_reservation_by_id(ReservationManager*, char*);

#endif