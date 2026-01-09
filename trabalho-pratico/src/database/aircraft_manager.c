#include "../../include/database/aircraft_manager.h"

typedef struct aircraftManager{
    GHashTable* aircraft_by_id;
}AircraftManager;

AircraftManager* create_aircraft_manager(void){
    AircraftManager* aircraft_manager = malloc(sizeof(struct aircraftManager));
    GHashTable* aircraft_by_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_aircraft
    );
    aircraft_manager->aircraft_by_id = aircraft_by_id;
    return aircraft_manager;
}

void add_aircraft(AircraftManager* aircraft_manager, Aircraft* aircraft){
    char* id = g_strdup(get_aircraft_identifier(aircraft));
    g_hash_table_insert(aircraft_manager->aircraft_by_id, id, aircraft);
}

GHashTable* get_all_aircrafts_by_id(AircraftManager* aircraft_manager){
    return aircraft_manager->aircraft_by_id;
}

Aircraft* get_aircraft_by_id(AircraftManager* aircraft_manager, const char* id){
   return (Aircraft*)g_hash_table_lookup(aircraft_manager->aircraft_by_id, id);
}

void destroy_aircraft_manager(AircraftManager* aircraft_manager){
    g_hash_table_destroy(aircraft_manager->aircraft_by_id);
    free(aircraft_manager);
}
