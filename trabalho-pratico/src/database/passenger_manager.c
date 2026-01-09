#include "../../include/database/passenger_manager.h"

typedef struct passengerManager{
	GHashTable* passenger_by_document_number;
} PassengerManager;

PassengerManager* create_passenger_manager(void){
    PassengerManager* passenger_manager = malloc(sizeof(struct passengerManager));
    GHashTable* passenger_by_document_number = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_passenger
    );
    passenger_manager->passenger_by_document_number = passenger_by_document_number;
    return passenger_manager;
}

void add_passenger(PassengerManager* passenger_manager, Passenger* passenger){
	char* id = g_strdup(get_passenger_doc_number(passenger));
	g_hash_table_insert(passenger_manager->passenger_by_document_number, id, passenger);
}

GHashTable* get_all_passengers_by_id(PassengerManager* passenger_manager){
    return passenger_manager->passenger_by_document_number;
}

Passenger* get_passenger_by_id(PassengerManager* passenger_manager, char* document_number){
   return (Passenger*)g_hash_table_lookup(passenger_manager->passenger_by_document_number, document_number);
}

void destroy_passenger_manager(PassengerManager* passenger_manager){
    g_hash_table_destroy(passenger_manager->passenger_by_document_number);
    free(passenger_manager);
}
