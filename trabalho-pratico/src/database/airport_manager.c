#include "../../include/database/airport_manager.h"

typedef struct airportManager{
	GHashTable* airport_by_code;
    GHashTable* q1_stats;
    int q1_built;
} AirportManager;

AirportManager* create_airport_manager(){
    AirportManager* airport_manager = malloc(sizeof(struct airportManager));
    GHashTable* airport_by_code = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_airport
    );

    GHashTable* q1_status = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        g_free
    );

    airport_manager->q1_stats = q1_status;
    airport_manager->airport_by_code = airport_by_code;

    airport_manager->q1_built = 0;

    return airport_manager;
}

void add_airport(AirportManager* airport_manager, Airport* airport){
	char* id = g_strdup(get_airport_code(airport));
	g_hash_table_insert(airport_manager->airport_by_code, id, airport);
}

GHashTable* get_all_airports_by_id(AirportManager* airport_manager){
    return airport_manager->airport_by_code;
}

GHashTable* get_q1_stats(AirportManager* airport_manager){
    return airport_manager->q1_stats;
}

int get_q1_built(AirportManager* airport_manager){
    return airport_manager->q1_built;
}

void set_q1_built(AirportManager* airport_manager, int new_value){
    airport_manager->q1_built = new_value;
}

Airport* get_airport_by_id(AirportManager* airport_manager, char code[]){
   return (Airport*)g_hash_table_lookup(airport_manager->airport_by_code, code);
}

void destroy_airport_manager(AirportManager* airport_manager){
    g_hash_table_destroy(airport_manager->airport_by_code);
    if (airport_manager->q1_stats) g_hash_table_destroy(airport_manager->q1_stats);
    free(airport_manager);
}
