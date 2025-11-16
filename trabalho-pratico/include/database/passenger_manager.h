#ifndef PASSENGER_MANAGER_H
#define PASSENGER_MANAGER_H

#include <glib.h>
#include <string.h>
#include "../models/passenger.h"

typedef struct passengerManager PassengerManager;

PassengerManager* create_passenger_manager();
void add_passenger(PassengerManager*, Passenger*);
const Passenger* get_passenger_by_id(PassengerManager*, char*);
void destroy_passenger_manager(PassengerManager*);

#endif