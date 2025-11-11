#ifndef RESERVATION_LOADER_H
#define RESERVATION_LOADER_H

#include <glib.h>
#include <string.h>
#include "../managers/reservation_manager.h"
#include "../models/reservas.h"
#include "../validations/utils_validation.h"
#include "../validations/reservation_validation.h"
#include "../validations/passenger_validation.h"
#include "../models/voos.h"

void construct_reservation(char **, GHashTable*, GHashTable*, GHashTable*, FILE*, int);

#endif
