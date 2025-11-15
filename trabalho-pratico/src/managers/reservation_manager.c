#include "../../include/managers/reservation_manager.h"

typedef struct reservation_manager{
	GHashTable* reservation_by_reservation_id;
} ReservationManager;

ReservationManager* create_reservation_manager(){
    ReservationManager* reservation_manager = malloc(sizeof(struct reservation_manager)); 
    GHashTable* reservation_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_reservation
    );
    return reservation_manager;
}

void add_reservation(ReservationManager* reservation_manager, Reservation* reservation){
	char* id = g_strdup(get_reservation_id(reservation));
	g_hash_table_insert(reservation_manager->reservation_by_reservation_id, id, reservation);
}

void destroy_aircraft(ReservationManager* reservation_manager){
    g_hash_table_destroy(reservation_manager->reservation_by_reservation_id);
    free(reservation_manager);
}