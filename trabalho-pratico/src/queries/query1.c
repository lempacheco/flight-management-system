#include "../../include/queries/query1.h"

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../../include/validations/utils_validation.h"
#include "../../include/validations/airport_validation.h"

void q1_inc_from_flight(AirportManager* airport_manager, Flight* flight) {
    if (!airport_manager || !flight) return;
    if (get_flight_status(flight) == CANCELLED) return;

    char* origin = get_flight_origin(flight);
    char* destination = get_flight_destination(flight);

    if (origin) {
        Airport* a_origin = get_airport_by_id(airport_manager, origin);
        if (a_origin) {
            int count_departures = get_airport_count_departures(a_origin);
            set_airport_count_departures(a_origin, count_departures+1);
        }
    }

    if (destination) {
        Airport* a_dest = get_airport_by_id(airport_manager, destination);
        if (a_dest) {
            int count_arrivals = get_airport_count_arrivals(a_dest);
            set_airport_count_arrivals(a_dest, count_arrivals+1);
        }
    }
}

void q1_on_reservation_added(AirportManager* airport_manager, FlightManager* flight_manager, Reservation* reservation) {
    if (!airport_manager || !flight_manager || !reservation) return;

    char* fid1 = get_reservation_flight_id1(reservation);
    char* fid2 = get_reservation_flight_id2(reservation);

    if (fid1 && fid1[0]) {
        Flight* f1 = get_flight_by_id(flight_manager, fid1);
        q1_inc_from_flight(airport_manager, f1);
    }

        if (fid2 && fid2[0]) {
        Flight* f2 = get_flight_by_id(flight_manager, fid2);
        q1_inc_from_flight(airport_manager, f2);
    }
}

void query1(AirportManager* airport_manager, char code[], Airport** airport_result, int* arrivals, int* departures) {
    if (!airport_manager || !airport_result || !arrivals || !departures) return;

    *airport_result = NULL;
    *arrivals = 0;
    *departures = 0;

        if (!code || !validate_airport_code(code)) return;

    Airport* a = get_airport_by_id(airport_manager, code);
    if (!a) return;

    *airport_result = a;
    *arrivals = get_airport_count_arrivals(a);
    *departures = get_airport_count_departures(a);
}