#include "../../include/queries/query6.h"
#include "glib.h"

typedef struct airport_list{
    char* code;
    int arrival_count;
} AirportList;

typedef struct q6{
    GHashTable* q6_data;
    GHashTable* flight_ht;
    GHashTable* passenger_ht;
    char* nationality;
} Q6;

void query6 (FlightManager* flight_manager, PassengerManager* passenger_manager, ReservationManager* reservation_manager, char* nationality, char** result_code, int* result_arrival_count){
    if (!result_code || !result_arrival_count) return;
    GHashTable* reservation_ht = get_all_reservations_by_id(reservation_manager);
    GHashTable* q6_data = NULL;
    q6_data = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, free_airport_list);

    Q6  q6;
    q6.flight_ht = get_all_flights_by_id(flight_manager);
    q6.passenger_ht = get_all_passengers_by_id(passenger_manager);
    q6.q6_data = q6_data;
    q6.nationality = nationality;

    g_hash_table_foreach(reservation_ht, accumulate_arrival_for_q6, &q6);

    AirportList best;
    best.code = NULL;
    best.arrival_count = -1;

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, q6_data);

    while (g_hash_table_iter_next(&iter, &key, &value)) {
        AirportList* airport_list = value;
        if(best.code == NULL || airport_cmp(airport_list, &best) < 0){
            best.code = airport_list->code;
            best.arrival_count = airport_list->arrival_count;
        }
    } 

    AirportList* a = g_hash_table_lookup(q6_data, "MDG");
    int b = a->arrival_count;
    printf("%d", b);

    if (best.code  == NULL) {
        g_hash_table_destroy(q6_data);
        return;
    }


    (*result_code)  = strdup(best.code);
    (*result_arrival_count) = best.arrival_count;

    g_hash_table_destroy(q6_data);


}

void accumulate_arrival_for_q6(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    Reservation* r = value;
    Q6* q6 = user_data;

    char* flight1 = get_reservation_flight_id1(r);
    char* flight2 = get_reservation_flight_id2(r);
    const char* nationality = get_q6_reservation_nationality(r);

    if (strcmp(nationality,q6->nationality)!=0) return;
    /* Flight* flight_1 = g_hash_table_lookup(q6->flight_ht, flights[0]);

    if (flight_1 == NULL || get_flight_status(flight_1)==CANCELLED) return;

    airport_list_insert(q6->q6_data, get_flight_destination(flight_1));

    if(flight2==NULL) return;

    Flight* flight_2 =g_hash_table_lookup(q6->flight_ht, flight2);


    if (flight_2 == NULL || get_flight_status(flight_2)==CANCELLED) return;

    airport_list_insert(q6->q6_data, get_flight_destination(flight_2));

    return;   */

    Flight* flight_1 = g_hash_table_lookup(q6->flight_ht, flight1);
        if (flight_1 != NULL && get_flight_status(flight_1) != CANCELLED) {
        airport_list_insert(q6->q6_data, get_flight_destination(flight_1));
    }

    if (flight2 != NULL) {
        Flight* flight_2 = g_hash_table_lookup(q6->flight_ht, flight2);
        if (flight_2 != NULL && get_flight_status(flight_2) != CANCELLED) {
            airport_list_insert(q6->q6_data, get_flight_destination(flight_2));
        }
    }
}

int airport_list_insert(GHashTable* q6_data, char* airport){
    AirportList* a = g_hash_table_lookup(q6_data, airport);
    if(a != NULL){
        a->arrival_count++;
        return 0;
    }
    else {
        AirportList* new_airport = g_new(AirportList, 1);
        new_airport->code = strdup(airport);
        new_airport->arrival_count = 1;

        char* key = g_strdup(airport);

        g_hash_table_insert(q6_data, key, new_airport);
        return 1;
    }
}

int airport_cmp(AirportList* a, AirportList* b){
    if (!a || !b) return 0;

    if (a->arrival_count > b->arrival_count) return -1;
    if (a->arrival_count < b->arrival_count) return 1;

    return strcmp(a->code, b->code);
}

void free_airport_list(gpointer data){
    AirportList* a = data;
    if (!a) return;
    free(a->code);
    g_free(a);
}
