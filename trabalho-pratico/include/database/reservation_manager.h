#ifndef RESERVATION_MANAGER_H
#define RESERVATION_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/reservation.h"

typedef struct reservationManager ReservationManager;

ReservationManager* create_reservation_manager();
void add_reservation(ReservationManager*, Reservation*);
void destroy_reservation_manager(ReservationManager*);
GHashTable* get_all_reservations_by_id(ReservationManager*);
GHashTable* get_total_per_week (ReservationManager*);
GHashTable* get_week_table (ReservationManager*, const char*);
Reservation* get_reservation_by_id(ReservationManager*, char*);

#endif
