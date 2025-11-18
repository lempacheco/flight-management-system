#ifndef RESERVATION_LOADER_H
#define RESERVATION_LOADER_H

#include <glib.h>
#include <string.h>
#include "../database/reservation_manager.h"
#include "../database/passenger_manager.h"
#include "../database/flight_manager.h"
#include "../models/reservation.h"
#include "../validations/utils_validation.h"
#include "../validations/reservation_validation.h"
#include "../validations/passenger_validation.h"
#include "../models/flight.h"

void construct_reservation(char **, ReservationManager*, PassengerManager*, FlightManager*, FILE*, int);

#endif
