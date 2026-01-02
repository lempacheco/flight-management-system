#include "../../include/queries/query5.h"
#include "glib.h"

typedef struct avgDelayByAirline{
    char* airline;
    int delay_count;
    float avg_delay;
    int avg_delay_rounded;
}AvgDelayByAirline;

void calc_avg_delay_by_airline(gpointer key, gpointer value, gpointer user_data) {
    DelayedFlightsByAirline* delayed_flights_by_airline = value;
    GArray* airlines_avg_delay = user_data;

    int delay_count = get_delayed_flight_by_airline_delayed_flights(delayed_flights_by_airline);
    float avg_delay = 0.0;
    if (delay_count > 0) {
        avg_delay = (float)get_delayed_flight_by_airline_total_delay(delayed_flights_by_airline) / delay_count;
    }

    AvgDelayByAirline entry = {
        .airline = key,
        .delay_count = delay_count,
        .avg_delay = avg_delay,
        .avg_delay_rounded = (int)(avg_delay * 1000.0f + 0.5f)
    };

    g_array_append_val(airlines_avg_delay, entry);
}

int compare_airline_avg_delay(const void* x, const void* y) {
    AvgDelayByAirline* a = (AvgDelayByAirline*)x;
    AvgDelayByAirline* b = (AvgDelayByAirline*)y;
    if (a->avg_delay_rounded < b->avg_delay_rounded) return 1;
    if (a->avg_delay_rounded > b->avg_delay_rounded) return -1;

    return strcmp(a->airline, b->airline);
}

void query5(FlightManager* fm, int n, char*** result_airlines, int** result_delay_count, float** result_avg_delay, int* len){
    int i;
    GHashTable* airlines_by_total_delayed_time = get_all_delayed_flights_by_airline(fm);
    GArray* airlines_avg_delay = get_all_airlines_avg_delay(fm);

    if (!airlines_avg_delay){
        airlines_avg_delay = g_array_new(FALSE, FALSE, sizeof(AvgDelayByAirline));
        g_hash_table_foreach(airlines_by_total_delayed_time, calc_avg_delay_by_airline, airlines_avg_delay);
        g_array_sort(airlines_avg_delay, compare_airline_avg_delay);
        set_all_airlines_avg_delay(fm, airlines_avg_delay);
    }

    *result_airlines = malloc(n*sizeof(char*));
    *result_delay_count = malloc(n*sizeof(int));
    *result_avg_delay = malloc(n*sizeof(float));
    (*len) = (int)airlines_avg_delay->len;
    AvgDelayByAirline result;
    for (i=0; i<n && i<(int)airlines_avg_delay->len; i++) {
        result = g_array_index(airlines_avg_delay, AvgDelayByAirline, i);
        (*result_airlines)[i] = strdup(result.airline);
        (*result_delay_count)[i] = result.delay_count;
        (*result_avg_delay)[i] = result.avg_delay;
    }
}
