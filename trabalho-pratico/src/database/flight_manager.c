#include "../../include/database/flight_manager.h"
#include "glib.h"

typedef struct delayedFlightsByAirline{
    int total_delay;
    int delayed_flights;
}DelayedFlightsByAirline;

typedef struct avgDelayByAirline{
    char* airline;
    int delay_count;
    float avg_delay;
}AvgDelayByAirline;

typedef struct flightManager{
    GHashTable* flight_by_id;
    GHashTable* flights_by_airport;
    GHashTable* airlines_by_total_delayed_time;
    GArray* airlines_avg_delay;
}FlightManager;

FlightManager* create_flight_manager(){
    FlightManager* flight_manager = malloc(sizeof(struct flightManager));
    GHashTable* flight_by_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_flight
    );
    flight_manager->flight_by_id = flight_by_id;

    flight_manager->flights_by_airport = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,      // free airport code string
        (GDestroyNotify)g_tree_destroy
    );

    GHashTable* airline_by_total_delayed_time =
        g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
    flight_manager->airlines_by_total_delayed_time = airline_by_total_delayed_time;

    GArray* airline_avg_delay = NULL;
    flight_manager->airlines_avg_delay = airline_avg_delay;

    return flight_manager;
}

gint compare_strings_with_data(gconstpointer a, gconstpointer b, __attribute__ ((unused)) gpointer user_data) {
    return strcmp((const char*)a, (const char*)b);
}

void add_flight(FlightManager* flight_manager, Flight* flight){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);

    char* actual_departure = get_flight_actual_departure(flight);
    if (actual_departure[0]){
        char* code = get_flight_origin(flight); // airport code
        GTree* tree = g_hash_table_lookup(flight_manager->flights_by_airport, code);
        if (!tree){
            tree = g_tree_new_full(compare_strings_with_data, NULL, g_free, NULL);
            g_hash_table_insert(flight_manager->flights_by_airport, g_strdup(code), tree);
        }

        gpointer count = g_tree_lookup(tree, actual_departure);
        if (!count){
            g_tree_insert(tree, g_strdup(actual_departure), GINT_TO_POINTER(1));
        }else{
            g_tree_insert(tree, g_strdup(actual_departure), GINT_TO_POINTER(GPOINTER_TO_INT(count)+1));
        }
    }

    if (get_flight_status(flight) == DELAYED) {
        const char* airline = get_flight_airline(flight);

        char* departure = get_flight_departure(flight);
        int delay = datetime_diff(actual_departure, departure);

        DelayedFlightsByAirline* stats = g_hash_table_lookup(flight_manager->airlines_by_total_delayed_time, airline);
        if (!stats) {
            stats = malloc(sizeof(DelayedFlightsByAirline));
            stats->delayed_flights = 1;
            stats->total_delay = delay;
            g_hash_table_insert(
                flight_manager->airlines_by_total_delayed_time,
                strdup(airline),
                stats
            );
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

GHashTable* get_all_flights_by_airport(FlightManager* flight_manager){
    return flight_manager->flights_by_airport;
}

GTree* get_flights_by_airport(FlightManager* flight_manager, char* code){
    return g_hash_table_lookup(flight_manager->flights_by_airport, code);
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

void destroy_flight_manager(FlightManager* flight_manager){
    if (!flight_manager) return;

    if (flight_manager->flight_by_id)
        g_hash_table_destroy(flight_manager->flight_by_id);

    if (flight_manager->flights_by_airport)
        g_hash_table_destroy(flight_manager->flights_by_airport);

    if (flight_manager->airlines_by_total_delayed_time)
        g_hash_table_destroy(flight_manager->airlines_by_total_delayed_time);

    if (flight_manager->airlines_avg_delay) {
        g_array_free(flight_manager->airlines_avg_delay, TRUE);
        flight_manager->airlines_avg_delay = NULL;
    }

    free(flight_manager);
}
