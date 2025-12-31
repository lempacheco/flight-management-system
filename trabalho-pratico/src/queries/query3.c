#include "../../include/queries/query3.h"
#include "glib.h"

typedef struct {
    const char* start;
    const char* end;
    int total;
} DateRangeCounter;

gboolean count_in_range(gpointer key, gpointer value, gpointer user_data){
    const char* date = (const char*)key;
    int count = GPOINTER_TO_INT(value);
    DateRangeCounter* drc = (DateRangeCounter*)user_data;

    if (strncmp(date, drc->start, 10) >= 0 && strncmp(date, drc->end, 10) <= 0) {
        drc->total += count;
    }
    return FALSE; // continue iteration
}

void query3(Datetime* initial_date, Datetime* final_date, FlightManager* flight_manager, AirportManager* airport_manager, __attribute__ ((unused)) Airport** result_airport, int* result_count){
    GHashTable* flights_by_airport = get_all_flights_by_airport(flight_manager);
    GHashTable* airport_ht = get_all_airports_by_id(airport_manager);

    // g_hash_table_foreach(flights_by_airport, );

    // if (*result_count) *result_airport = g_hash_table_lookup(airport_ht, max_code);
    // else *result_airport = NULL;


    GHashTableIter iter;
    gpointer key, value;

    char* best_airport = NULL;
    int max_count = 0;
    const char* start = get_datetime_value(initial_date);
    const char* end = get_datetime_value(final_date);

    g_hash_table_iter_init(&iter, flights_by_airport);
    while (g_hash_table_iter_next(&iter, &key, &value)) {
        const char* airport = (const char*)key;
        GTree* tree = (GTree*)value;

        DateRangeCounter drc = {
            .start = start,
            .end = end,
            .total = 0
        };
        g_tree_foreach(tree, count_in_range, &drc);

        if (drc.total > max_count ||
            (drc.total == max_count && (!best_airport || strcmp(airport, best_airport) < 0))) {
            max_count = drc.total;
            best_airport = (char*)airport;
        }
    }

    *result_count = max_count;
    if (*result_count) *result_airport = g_hash_table_lookup(airport_ht, best_airport);
    else *result_airport = NULL;
}
