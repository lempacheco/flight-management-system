#include "../../include/database/reservation_manager.h"

typedef struct reservationManager{
	GHashTable* reservation_by_reservation_id;
} ReservationManager;

ReservationManager* create_reservation_manager(){
    ReservationManager* reservation_manager = malloc(sizeof(struct reservationManager));
    GHashTable* reservation_by_reservation_id = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_reservation
    );
    reservation_manager->reservation_by_reservation_id = reservation_by_reservation_id;
    return reservation_manager;
}

void add_reservation(ReservationManager* reservation_manager, Reservation* reservation){
	char* id = g_strdup(get_reservation_id(reservation));
	g_hash_table_insert(reservation_manager->reservation_by_reservation_id, id, reservation);
}

GHashTable* get_all_reservations_by_id(ReservationManager* reservation_manager){
    return reservation_manager->reservation_by_reservation_id;
}

Reservation* get_reservation_by_id(ReservationManager* reservation_manager, char* id){
   return (Reservation*)g_hash_table_lookup(reservation_manager->reservation_by_reservation_id, id);
}

void destroy_reservation_manager(ReservationManager* reservation_manager){
    g_hash_table_destroy(reservation_manager->reservation_by_reservation_id);
    free(reservation_manager);
}
