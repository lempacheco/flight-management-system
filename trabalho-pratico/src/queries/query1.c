#include "../../include/queries/query1.h"

typedef struct q1 {
    const char *airport_code;
    FlightManager *flight_manager;
    int arrivals;
    int departures;
    GHashTable *arrival_docs;    // set de doc_numbers que já contámos em chegadas
    GHashTable *departure_docs;  // set de doc_numbers que já contámos em partidas
} Q1;

void count_reservation_flights(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data) {
    Reservation *reservation = value;
    Q1 *sq1 = user_data;

    if (!reservation || !sq1 || !sq1->flight_manager || !sq1->airport_code) return;

    char **fids = get_reservation_flight_ids(reservation);
    if (fids == NULL) return;

    const char *doc = get_reservation_document_number(reservation);
    if (doc == NULL || doc[0] == '\0') return;

    for (int i = 0; i < 2; i++) {   // assumindo no máximo 2 voos por reserva
        char *fid = fids[i];
        if (fid == NULL) continue;

        Flight *f = get_flight_by_id(sq1->flight_manager, fid);
        if (f == NULL) continue;

        FlightStatus status = get_flight_status(f);
        if (status == CANCELLED) continue;

        char *origin = get_flight_origin(f);
        char *destination = get_flight_destination(f);

        // PARTIDAS
        if (origin && strcmp(origin, sq1->airport_code) == 0) {
            // se ainda não contámos este doc_number como passageiro que saiu
            if (!g_hash_table_contains(sq1->departure_docs, doc)) {
                // guardar uma cópia do doc_number no set
                g_hash_table_insert(
                    sq1->departure_docs,
                    g_strdup(doc),       // key
                    GINT_TO_POINTER(1)   // value dummy
                );
                sq1->departures++;
            }
        }

        // CHEGADAS
        if (destination && strcmp(destination, sq1->airport_code) == 0) {
            if (!g_hash_table_contains(sq1->arrival_docs, doc)) {
                g_hash_table_insert(
                    sq1->arrival_docs,
                    g_strdup(doc),
                    GINT_TO_POINTER(1)
                );
                sq1->arrivals++;
            }
        }
    }
}


void q1_count_arrivals_departures(ReservationManager* reservation_manager,
                                  FlightManager* flight_manager,
                                  char code[],
                                  int *arrivals,
                                  int *departures) {

    if (arrivals)   *arrivals   = 0;
    if (departures) *departures = 0;

    if (!reservation_manager || !flight_manager || !code) return;

    Q1 sq1;
    sq1.airport_code   = code;
    sq1.flight_manager = flight_manager;
    sq1.arrivals   = 0;
    sq1.departures = 0;

    // sets de documentação já contada
    sq1.arrival_docs = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
    sq1.departure_docs = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);

    GHashTable *reservation_ht = get_all_reservations_by_id(reservation_manager);
    if (reservation_ht != NULL) {
        g_hash_table_foreach(reservation_ht, count_reservation_flights, &sq1);
    }

    if (arrivals)   *arrivals   = sq1.arrivals;
    if (departures) *departures = sq1.departures;

    // libertar os sets
    g_hash_table_destroy(sq1.arrival_docs);
    g_hash_table_destroy(sq1.departure_docs);
}


void query1(AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], Airport** airport_result, int* arrivals, int* departures) {
    if (validate_airport_code(code)==0) return;

    if (airport_manager == NULL || reservation_manager == NULL || flight_manager == NULL) return;
    if (arrivals != NULL) *arrivals = 0;
    if (departures != NULL) *departures = 0;
    if (airport_result != NULL) *airport_result = NULL;

    Airport* a = get_airport_by_id(airport_manager, code);
    if (!a) return;

    if (airport_result != NULL) *airport_result = a;

    q1_count_arrivals_departures(reservation_manager, flight_manager, code, arrivals, departures);

}
