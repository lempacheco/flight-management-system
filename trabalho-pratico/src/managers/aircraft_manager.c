#include "../../include/managers/aircraft_manager.h"

typedef struct aircraft_manager{
	GHashTable* aircraft_by_identifier;
} AircraftManager;

AircraftManager* create_aircraft_manager(){
    AircraftManager* aircraft_manager = malloc(sizeof(struct aircraft_manager));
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

GHashTable* get_aircraft_hashtable(AircraftManager* aircraft_manager){
    return aircraft_manager->aircraft_by_identifier;
}

Aircraft* lookup_aircraft(AircraftManager* aircraft_manager, char* identifier){
    return (Aircraft*)g_hash_table_lookup(aircraft_manager->aircraft_by_identifier, identifier);
}

void insert_aircraft_in_hashtable(AircraftManager* aircraft_manager, Aircraft* aircraft){
    g_hash_table_insert(get_aircraft_hashtable(aircraft_manager), get_aircraft_identifier(aircraft), aircraft);
}

void destroy_aircraft(AircraftManager* aircraft_manager){
    g_hash_table_destroy(aircraft_manager->aircraft_by_identifier);
    free(aircraft_manager);
}