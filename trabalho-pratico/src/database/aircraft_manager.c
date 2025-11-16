#include "../../include/database/aircraft_manager.h"

typedef struct aircraftManager{
	GHashTable* aircraft_by_identifier;
} AircraftManager;

AircraftManager* create_aircraft_manager(){
    AircraftManager* aircraft_manager = malloc(sizeof(struct aircraftManager));
    GHashTable* aircraft_by_identifier = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_aircraft
    );
    aircraft_manager->aircraft_by_identifier = aircraft_by_identifier;
    return aircraft_manager;
}

void add_aircraft(AircraftManager* aircraft_manager, Aircraft* aircraft){
	char* id = g_strdup(get_aircraft_identifier(aircraft));
	g_hash_table_insert(aircraft_manager->aircraft_by_identifier, id, aircraft);
}

const GHashTable* get_all_flights_by_id(AircraftManager* aircraft_manager){
    return aircraft_manager->aircraft_by_identifier;
}

const Aircraft* get_aircraft_by_id(AircraftManager* aircraft_manager, char* id){
   return (Aircraft*)g_hash_table_lookup(aircraft_manager->aircraft_by_identifier, id);
}

void destroy_aircraft_manager(AircraftManager* aircraft_manager){
    g_hash_table_destroy(aircraft_manager->aircraft_by_identifier);
    free(aircraft_manager);
}