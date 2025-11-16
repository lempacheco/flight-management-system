#include "../../include/database/airport_manager.h"

typedef struct airportManager{
	GHashTable* airport_by_code;
} AirportManager;

AirportManager* create_airport_manager(){
    AirportManager* airport_manager = malloc(sizeof(struct airportManager));
    GHashTable* airport_by_code = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_airport
    );
    airport_manager->airport_by_code = airport_by_code;
    return airport_manager;
}

void add_airport(AirportManager* airport_manager, Airport* airport){
	char* id = g_strdup(get_airport_code(airport));
	g_hash_table_insert(airport_manager->airport_by_code, id, airport);
}


const GHashTable* get_all_flights_by_id(AirportManager* airport_manager){
    return airport_manager->airport_by_code;
}

const Airport* get_airport_by_id(AirportManager* airport_manager, char* code){
   return (Airport*)g_hash_table_lookup(airport_manager->airport_by_code, code);
}

void destroy_airport_manager(AirportManager* airport_manager){
    g_hash_table_destroy(airport_manager->airport_by_code);
    free(airport_manager);
}