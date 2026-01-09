#include "../../include/database/flight_manager.h"

#include "../../include/models/datetime.h"

typedef struct delayedFlightsByAirline{
    int total_delay;
    int delayed_flights;
}DelayedFlightsByAirline;

typedef struct avgDelayByAirline{
    char* airline;
    int delay_count;
    float avg_delay;
}AvgDelayByAirline;

typedef struct dayList {
    int *days;
    int size;
    int capacity;
} DayList;

typedef struct flightManager{
    GHashTable* flight_by_id;

    DayList *tmp_departure_days;
    int tmp_departure_days_cap;
    int tmp_departure_days_size;

    GHashTable* airlines_by_total_delayed_time;
    GArray* airlines_avg_delay;
}FlightManager;

FlightManager* create_flight_manager(void){
    FlightManager* flight_manager = malloc(sizeof(struct flightManager));
    GHashTable* flight_by_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_flight
    );
    flight_manager->flight_by_id = flight_by_id;

    flight_manager->tmp_departure_days_cap = 1024;
    flight_manager->tmp_departure_days_size = 0;
    flight_manager->tmp_departure_days = malloc(flight_manager->tmp_departure_days_cap*sizeof(DayList));

    GHashTable* airline_by_total_delayed_time = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
    flight_manager->airlines_by_total_delayed_time = airline_by_total_delayed_time;

    GArray* airline_avg_delay = NULL;
    flight_manager->airlines_avg_delay = airline_avg_delay;

    return flight_manager;
}

gint compare_strings_with_data(gconstpointer a, gconstpointer b, __attribute__ ((unused)) gpointer user_data) {
    return strcmp((const char*)a, (const char*)b);
}

void add_flight(FlightManager* flight_manager, Flight* flight, int airport_id, int datetime_as_integer){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);

    FlightStatus flight_status = get_flight_status(flight);

    while (airport_id >= flight_manager->tmp_departure_days_cap) {
            flight_manager->tmp_departure_days_cap *= 2;
            flight_manager->tmp_departure_days = realloc(flight_manager->tmp_departure_days, flight_manager->tmp_departure_days_cap * sizeof(DayList));
        }

        for (int i = flight_manager->tmp_departure_days_size; i <= airport_id; i++) {
            flight_manager->tmp_departure_days[i].size = 0;
            flight_manager->tmp_departure_days[i].capacity = 8;
            flight_manager->tmp_departure_days[i].days = malloc(8 * sizeof(int));
        }

        if (airport_id >= flight_manager->tmp_departure_days_size)
            flight_manager->tmp_departure_days_size = airport_id + 1;

        if (flight_status != CANCELLED) {
            DayList* dl = &flight_manager->tmp_departure_days[airport_id];

            if (dl->size >= dl->capacity) {
                dl->capacity *= 2;
                dl->days = realloc(dl->days, dl->capacity * sizeof(int));
            }

            dl->days[dl->size++] = datetime_as_integer;
        }


    if (flight_status == DELAYED) {
        const char* airline = get_flight_airline(flight);
        char* actual_departure = get_flight_actual_departure(flight);

        char* departure = get_flight_departure(flight);
        int delay = datetime_diff(actual_departure, departure);

        DelayedFlightsByAirline* stats = g_hash_table_lookup(flight_manager->airlines_by_total_delayed_time, airline);
        if (!stats) {
            stats = malloc(sizeof(DelayedFlightsByAirline));
            stats->delayed_flights = 1;
            stats->total_delay = delay;
            g_hash_table_insert(flight_manager->airlines_by_total_delayed_time, strdup(airline), stats);
        }else{
            stats->total_delay += delay;
            stats->delayed_flights++;
        }
    }
}

GHashTable* get_all_flights_by_id(FlightManager* flight_manager){
    return flight_manager->flight_by_id;
}

Flight* get_flight_by_id(FlightManager* flight_manager, char* id){
   return (Flight*)g_hash_table_lookup(flight_manager->flight_by_id, id);
}

GHashTable* get_all_delayed_flights_by_airline(FlightManager* flight_manager){
    return flight_manager->airlines_by_total_delayed_time;
}

DelayedFlightsByAirline* get_delayed_flight_by_airline(FlightManager* flight_manager, char* airline){
   return (DelayedFlightsByAirline*)g_hash_table_lookup(flight_manager->airlines_by_total_delayed_time, airline);
}

int get_delayed_flight_by_airline_total_delay(DelayedFlightsByAirline* r){
    return r->total_delay;
}

int get_delayed_flight_by_airline_delayed_flights(DelayedFlightsByAirline* r){
    return r->delayed_flights;
}

GArray* get_all_airlines_avg_delay(FlightManager* flight_manager){
    return flight_manager->airlines_avg_delay;
}

void set_all_airlines_avg_delay(FlightManager* flight_manager, GArray* airlines_avg_delay){
    if (flight_manager->airlines_avg_delay) free(flight_manager->airlines_avg_delay);
    flight_manager->airlines_avg_delay = airlines_avg_delay;
}

const DayList* get_departure_days_for_airport(FlightManager* fm, int airport_id) {
    if (airport_id < 0 || airport_id >= fm->tmp_departure_days_size) return NULL;
    return &fm->tmp_departure_days[airport_id];
}

int get_departure_days_size(const DayList* dl){
    if (!dl) return 0;
    return dl->size;
}

static int cmp_int(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void sort_flight_manager_tmp_departure_days(FlightManager* fm) {
    for (int i = 0; i < fm->tmp_departure_days_size; i++) {
        DayList* dl = &fm->tmp_departure_days[i];
        if (dl->size > 1) {
            qsort(dl->days, dl->size, sizeof(int), cmp_int);
        }
    }
}

int lower_bound(const int* a, int n, int value) {
    int l = 0, r = n;
    while (l < r) {
        int m = (l + r) / 2;
        if (a[m] < value) l = m + 1;
        else r = m;
    }
    return l;
}

int upper_bound(const int* a, int n, int value) {
    int l = 0, r = n;
    while (l < r) {
        int m = (l + r) / 2;
        if (a[m] <= value) l = m + 1;
        else r = m;
    }
    return l;
}

int count_departures_in_range(const DayList* dl, int start_day, int end_day) {
    if (!dl || dl->size == 0) return 0;
    int l = lower_bound(dl->days, dl->size, start_day);
    int r = upper_bound(dl->days, dl->size, end_day);
    return r - l;
}

void destroy_flight_manager(FlightManager* flight_manager){
    if (flight_manager->tmp_departure_days) {
        // you MUST store airport_count to do this safely
        for (int i = 0; i < flight_manager->tmp_departure_days_size; i++) {
            free(flight_manager->tmp_departure_days[i].days);
        }
        free(flight_manager->tmp_departure_days);
    }

    g_hash_table_destroy(flight_manager->flight_by_id);
    g_hash_table_destroy(flight_manager->airlines_by_total_delayed_time);

    if (flight_manager->airlines_avg_delay)
        g_array_free(flight_manager->airlines_avg_delay, TRUE);

    free(flight_manager);
}

