#include "../../include/managers/reservation_manager.h"

GHashTable* reservation_ht_new(){
    GHashTable* reservation_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_reservation
    );
    return reservation_ht;
}

void add_reservation(GHashTable* reservation_ht, Reservation* reservation){
	char* id = g_strdup(get_reservation_id(reservation));
	g_hash_table_insert(reservation_ht, id, reservation);
}