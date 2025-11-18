#ifndef PASSENGER_LOADER_H
#define PASSENGER_LOADER_H

#include <glib.h>
#include <string.h>
#include "../database/passenger_manager.h"
#include "../models/passenger.h"
#include "../validations/utils_validation.h"
#include "../validations/passenger_validation.h"
#include "../validations/datetime_validation.h"

void construct_passenger(char **, PassengerManager*, FILE*, int);


#endif
