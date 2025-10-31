#include "../../include/loader/reservation_loader.h"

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

/* void construct_reservation(char **attributes, GHashTable* reservation_ht,FILE* errors_file, int len) {
  	//se der erro

    if (!attributes || !reservation_ht) {
        printf("ERRO1");
        return;
    }

    char** flight_ids= string_to_reservation_flight_ids(attributes[1]);
    int extra_luggage = atoi(attributes[5]);
    int priority_boarding = atoi(attributes[6]);
    if(validate_reservation_id(attributes[0])&&validate_flight_ids(flight_ids)&&validate_document_number(attributes[2])&&validate_seat(attributes[3])&&validate_extra_luggage(extra_luggage)&&validate_priority_boarding(priority_boarding)) return;

	Reservation* reservation = create_reservation(attributes[0],
                                     flight_ids,
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     extra_luggage,
                                     priority_boarding,
                                     attributes[7]
                                    );
    if (!reservation){
        printf("ERRO");
        return;
    }
  	add_reservation(reservation_ht, reservation);
}
 */