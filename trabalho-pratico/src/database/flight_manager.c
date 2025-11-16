#include "../../include/database/flight_manager.h"

typedef struct flightManager{
    GHashTable* flight_by_id;
} FlightManager;

FlightManager* create_flight_manager(){
    FlightManager* flight_manager = malloc(sizeof(struct flightManager));
    GHashTable* flight_by_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_flight
    );
    flight_manager->flight_by_id = flight_by_id;
    return flight_manager;
}

void add_flight(FlightManager* flight_manager, Flight* flight){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);
}

const GHashTable* get_all_flights_by_id(FlightManager* flight_manager){
    return flight_manager->flight_by_id;
}

const Flight* get_flight_by_id(FlightManager* flight_manager, char* id){
   return (Flight*)g_hash_table_lookup(flight_manager->flight_by_id, id);
}

void destroy_flight_manager(FlightManager* flight_manager){
    g_hash_table_destroy(flight_manager->flight_by_id);
    free(flight_manager);
}