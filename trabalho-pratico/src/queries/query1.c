#include "../../include/queries/query1.h"

typedef struct q1 {
    char airport_code[4];
    FlightManager *flight_manager;
    int arrivals;
    int departures;
} Q1;

void count_reservation_flights(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data) {
    Reservation *reservation = value;
    Q1 *sq1 = user_data;

    if (!reservation || !sq1 || !sq1->flight_manager) return;

    char **flight_ids = get_reservation_flight_ids(reservation);
    if (flight_ids == NULL) return;

    const char *doc = get_reservation_document_number(reservation);

    for (int i=0; i<2; i++) {
        char *flight_id = flight_ids[i];
        if (flight_id != NULL) {
            Flight *flight = get_flight_by_id(sq1->flight_manager, flight_id);
            if (flight != NULL){
                FlightStatus status = get_flight_status(flight);
                if (status != CANCELLED) {
                    char *origin = get_flight_origin(flight);
                    char *destination = get_flight_destination(flight);

                    // origins
                    if (origin && strcmp(origin, sq1->airport_code) == 0)
                            sq1->departures++;

                    // CHEGADAS
                    if (destination && strcmp(destination, sq1->airport_code) == 0)
                            sq1->arrivals++;
                }
            }
        }
    }
}


void q1_count_arrivals_departures(ReservationManager* reservation_manager,
                                  FlightManager* flight_manager,
                                  char code[],
                                  int *arrivals,
                                  int *departures) {

    *arrivals = 0;
    *departures = 0;

    if (!reservation_manager || !flight_manager || !code) return;

    Q1 sq1;
    strcpy(sq1.airport_code, code);
    sq1.flight_manager = flight_manager;
    sq1.arrivals = 0;
    sq1.departures = 0;

    GHashTable *reservation_ht = get_all_reservations_by_id(reservation_manager);
    if (reservation_ht == NULL) return;

    g_hash_table_foreach(reservation_ht, count_reservation_flights, &sq1);

    if (arrivals) *arrivals = sq1.arrivals;
    if (departures) *departures = sq1.departures;
}


void query1(AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], Airport** airport_result, int* arrivals, int* departures) {
    if (!airport_manager || !reservation_manager || !flight_manager || !arrivals || !departures || !airport_result) return;

    if (validate_airport_code(code)==0) return;

    Airport* a = get_airport_by_id(airport_manager, code);
    if (!a) return;

    *airport_result = a;

    q1_count_arrivals_departures(reservation_manager, flight_manager, code, arrivals, departures);
}
