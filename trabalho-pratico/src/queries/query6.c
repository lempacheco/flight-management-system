#include "../../include/queries/query6.h"
#include "glib.h"

typedef struct airport_list{
    char* code;
    int arrival_count;
} Airport_list;

void query6 (FlightManager* flight_manager, PassengerManager* passenger_manager, ReservationManager* reservation_manager, char* nationality, char** result_code, int* result_arrival_count){
    if (!result_code || !result_arrival_count) return;
    GHashTable* reservation_ht = get_all_reservations_by_id(reservation_manager);
    GHashTable* passenger_ht = get_all_passengers_by_id(passenger_manager);
    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);
    GList* values = NULL;
    values = g_hash_table_get_values(reservation_ht);
    GHashTable* q6_data = NULL;
    q6_data = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);

    for (; values!=NULL; values = values->next) {
        Reservation* r = values->data;
        char** flights = get_reservation_flight_ids(r);
        const char* document_number = get_reservation_document_number(r);
        Passenger* p = (Passenger*)g_hash_table_lookup(passenger_ht, document_number);
        if (p!=NULL && strcmp(get_passenger_nationality(p),nationality)==0){
            Flight* flight_1 =g_hash_table_lookup(flight_ht, flights[0]);
            if (flight_1 != NULL &&get_flight_status(flight_1)!=CANCELLED){
                airport_list_insert(q6_data, get_flight_destination(flight_1));
            }
            if(flights[1]!=NULL){
                Flight* flight_2 =g_hash_table_lookup(flight_ht, flights[1]);
                if (flight_2 != NULL && get_flight_status(flight_2)!=CANCELLED){
                    airport_list_insert(q6_data, get_flight_destination(flight_2));
                }
            }
        }
    }

    GArray* results = g_array_new(FALSE, FALSE, sizeof(Airport_list*));
    g_hash_table_foreach(q6_data,create_array_airport_list, results);


    if (results->len == 0) {
    *result_code = NULL;
    *result_arrival_count = 0;
    g_list_free(values);
    g_array_free(results, TRUE);
    g_hash_table_destroy(q6_data);
    return;
    }


     g_array_sort(results,compare_arrival_count_and_code);

    /* *result_code = malloc(5*sizeof(char));
    *result_arrival_count = malloc(sizeof(int)); */
    Airport_list* index = g_array_index(results, Airport_list*, 0);
    (*result_code)  = strdup(index->code);
    (*result_arrival_count) = index->arrival_count;


    g_list_free(values);
    g_array_free(results,TRUE);
    g_hash_table_destroy(q6_data);
}


int airport_list_insert(GHashTable* q6_data, char* airport){
    Airport_list* a = g_hash_table_lookup(q6_data, airport);
    if(a != NULL){
        a->arrival_count++;
        return 0;
    }
    else {
        Airport_list* new_airport = g_new(Airport_list, 1);
        new_airport->code = strdup(airport);
        new_airport->arrival_count = 1;

        char* key = g_strdup(airport);

        g_hash_table_insert(q6_data, key, new_airport);
        return 1;
    }
}

void create_array_airport_list(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    GArray* array = (GArray*) user_data;
    Airport_list* f = (Airport_list*) value;
    g_array_append_val(array, f);
}

gint compare_arrival_count_and_code(gconstpointer a, gconstpointer b) {
    const Airport_list* results1 = *(const Airport_list* const*) a;
    const Airport_list* results2 = *(const Airport_list* const*) b;


    if (results1->arrival_count > results2->arrival_count)
        return -1;
    else if (results1->arrival_count < results2->arrival_count)
        return 1;

    return g_strcmp0(results1->code,
                     results2->code);
}