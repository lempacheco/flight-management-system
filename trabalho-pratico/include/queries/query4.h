#ifndef QUERY4_H
#define QUERY4_H

#include <glib.h>
#include "time.h"
#include "../loader/loader.h"

typedef struct passengerspent PassengerSpent;
typedef struct top10 Top10;

void insert_top10(Top10*, char*, float);
int cmp_week_with_filters(char*, Datetime*, Datetime*);
void query4 (ReservationManager*, PassengerManager*, Datetime*, Datetime*, Passenger**, int*);


#endif