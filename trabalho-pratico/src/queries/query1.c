#include "../../include/queries/query1.h"


typedef struct q1{
    int arrivals;
    int departures;
} Q1;

typedef struct q1Data {
    AirportManager* airport_manager;
    FlightManager* flight_manager;
} Q1Data;

Q1* get_or_create_q1_stats (AirportManager* airport_manager, const char code[]){

    if (!airport_manager || !code) return NULL;

    GHashTable *stats_ht = get_q1_stats(airport_manager);
    if (!stats_ht) return NULL;

    Q1 *q1 = g_hash_table_lookup(stats_ht, code);

    if (!q1) {
        // aloca e inicializa a 0 (arrivals=0, departures=0)
        q1 = g_new0(Q1, 1);

        g_hash_table_insert(
            stats_ht,
            g_strdup(code),
            q1
        );
    }

    return q1;
}

void q1_accumulate_reservation(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data) {
    Reservation* reservation = value;
    Q1Data* q1data = user_data;

    if (!reservation || !q1data->airport_manager || !q1data->flight_manager) return;

    char* fid1 = get_reservation_flight_id1(reservation);
    char* fid2 = get_reservation_flight_id2(reservation);
    if (!fid1) return;

    if (fid1 != NULL){
        Flight *flight = get_flight_by_id(q1data->flight_manager, fid1);
        if (flight != NULL){
            FlightStatus status = get_flight_status(flight);
            if (status != CANCELLED) {
                char *origin = get_flight_origin(flight);
                char *destination = get_flight_destination(flight);

                if (origin) {
                    Q1 *s_origin = get_or_create_q1_stats(q1data->airport_manager, origin);
                    if (s_origin) s_origin->departures++;
                }

                if (destination) {
                    Q1 *s_dest = get_or_create_q1_stats(q1data->airport_manager, destination);
                    if (s_dest) s_dest->arrivals++;
                }
            }

        }
    }

    if (fid2 != NULL){
        Flight *flight = get_flight_by_id(q1data->flight_manager, fid2);
        if (flight != NULL){
            FlightStatus status = get_flight_status(flight);
            if (status != CANCELLED) {
                char *origin = get_flight_origin(flight);
                char *destination = get_flight_destination(flight);

                if (origin) {
                    Q1 *s_origin = get_or_create_q1_stats(q1data->airport_manager, origin);
                    if (s_origin) s_origin->departures++;
                }

                if (destination) {
                    Q1 *s_dest = get_or_create_q1_stats(q1data->airport_manager, destination);
                    if (s_dest) s_dest->arrivals++;
                }
            }

        }
    }
}

// para cada reserva faz -> q1_accumulate_reservation
void build_q1_stats (AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager){

    if (!airport_manager || !reservation_manager || !flight_manager) return;

    if (get_q1_built(airport_manager))
        return;

    GHashTable* reservation_ht = get_all_reservations_by_id(reservation_manager);
    if (!reservation_ht) {
        set_q1_built(airport_manager, 1);
        return;
    }

    Q1Data q1data;
    q1data.airport_manager = airport_manager;
    q1data.flight_manager  = flight_manager;

    g_hash_table_foreach(reservation_ht, q1_accumulate_reservation, &q1data);

    set_q1_built(airport_manager, 1);
}

void query1(AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], Airport** airport_result, int* arrivals, int* departures){

    if (!airport_manager || !reservation_manager || !flight_manager ||
        !airport_result || !arrivals || !departures)
        return;

    if (!validate_airport_code(code))
        return;

    Airport* a = get_airport_by_id(airport_manager, code);
    if (!a) return;

    *airport_result = a;

    build_q1_stats(airport_manager, reservation_manager, flight_manager);

    GHashTable* q1_stats_ht = get_q1_stats(airport_manager);
    Q1* stats = NULL;

    if (q1_stats_ht)
        stats = g_hash_table_lookup(q1_stats_ht, code);

    if (!stats) {
        *arrivals   = 0;
        *departures = 0;
    } else {
        *arrivals   = stats->arrivals;
        *departures = stats->departures;
    }
}
