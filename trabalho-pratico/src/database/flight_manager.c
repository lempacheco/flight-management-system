#include "../../include/database/flight_manager.h"
#include "glib.h"
#include "glibconfig.h"

typedef struct flightManager{
    GHashTable* flight_by_id;
    GHashTable* flights_by_airport; // key: airport code, value: AVLTree*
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


    return flight_manager;
}

gint compare_strings_with_data(gconstpointer a, gconstpointer b, gpointer user_data) {
    return strcmp((const char*)a, (const char*)b);
}

void add_flight(FlightManager* flight_manager, Flight* flight){
    char* id = g_strdup(get_flight_id(flight));
    g_hash_table_insert(flight_manager->flight_by_id, id, flight);

    Datetime* ad = get_flight_actual_departure(flight);
    if (ad){
        char* code = get_flight_origin(flight); // airport code
        const char* adv = get_datetime_value(ad);
        GTree* tree = g_hash_table_lookup(flight_manager->flights_by_airport, code);
        if (!tree){
            tree = g_tree_new_full(compare_strings_with_data, NULL, g_free, NULL);
            g_hash_table_insert(flight_manager->flights_by_airport, g_strdup(code), tree);
        }

        gpointer count = g_tree_lookup(tree, adv);
        if (!count){
            g_tree_insert(tree, g_strdup(adv), GINT_TO_POINTER(1));
        }else{
            g_tree_insert(tree, g_strdup(adv), GINT_TO_POINTER(GPOINTER_TO_INT(count)+1));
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


void destroy_flight_manager(FlightManager* flight_manager){
    g_hash_table_destroy(flight_manager->flight_by_id);
    g_hash_table_destroy(flight_manager->flights_by_airport);

    free(flight_manager);
}
