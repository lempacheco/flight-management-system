#include "../../include/queries/query3.h"
#include "glib.h"

void query3(Datetime* initial_date, Datetime* final_date, FlightManager* flight_manager, AirportManager* airport_manager, __attribute__ ((unused)) Airport** result_airport, int* result_count){
    GHashTable* flights_by_airport = get_all_flights_by_airport(flight_manager);
    GHashTable* airport_ht = get_all_airports_by_id(airport_manager);

    char max_code[4];
    *result_count = max_count_between(flights_by_airport, initial_date, final_date, max_code);

    if (*result_count) *result_airport = g_hash_table_lookup(airport_ht, max_code);
    else *result_airport = NULL;
}
