#include "../../include/database/airport_manager.h"

typedef struct airportManager{
	GHashTable* airport_by_code;
	Airport** airports_by_int_id;
	int next_integer_id;
	int airports_by_int_id_cap;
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
    airport_manager->next_integer_id = 0;
    
    airport_manager->airports_by_int_id_cap = 1024;
    airport_manager->airports_by_int_id = malloc(airport_manager->airports_by_int_id_cap * sizeof(Airport*));


    return airport_manager;
}

void add_airport(AirportManager* airport_manager, Airport* airport){
	char* id = g_strdup(get_airport_code(airport));
	set_airport_integer_id(airport, airport_manager->next_integer_id);
	g_hash_table_insert(airport_manager->airport_by_code, id, airport);
	
	if (airport_manager->next_integer_id >= airport_manager->airports_by_int_id_cap){
	    airport_manager->airports_by_int_id_cap *= 2;
		airport_manager->airports_by_int_id = realloc(airport_manager->airports_by_int_id, airport_manager->airports_by_int_id_cap*sizeof(Airport*));
	}
	airport_manager->airports_by_int_id[airport_manager->next_integer_id] = airport;
	
	airport_manager->next_integer_id++;
}

GHashTable* get_all_airports_by_id(AirportManager* airport_manager){
    return airport_manager->airport_by_code;
}

Airport* get_airport_by_id(AirportManager* airport_manager, char code[]){
   return (Airport*)g_hash_table_lookup(airport_manager->airport_by_code, code);
}

Airport** get_all_airports_by_int_id(AirportManager* airport_manager){
    return airport_manager->airports_by_int_id;
}

Airport* get_airport_by_int_id(AirportManager* airport_manager, int id){
    if (id < 0 || id >= airport_manager->next_integer_id) return NULL;
    return airport_manager->airports_by_int_id[id];
}

int get_airports_by_int_id_size(AirportManager* airport_manager){
    return airport_manager->next_integer_id;
}

void destroy_airport_manager(AirportManager* airport_manager){
    g_hash_table_destroy(airport_manager->airport_by_code);
    free(airport_manager->airports_by_int_id);
    free(airport_manager);
}
