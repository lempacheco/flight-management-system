#include "../../include/loader/reservation_loader.h"

GHashTable* aircraft_ht_new(){
    GHashTable* aircraft_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_aircraft
    );
    return aircraft_ht;
}

void add_aircraft(GHashTable* aircraft_ht, Aircraft* aircraft){
	char* id = g_strdup(get_reservation_code(aircraft));
	g_hash_table_insert(aircraft_ht, id, aircraft);
}

void construct_aircraft(char **attributes, GHashTable* aircraft_ht,FILE* errors_file, int len) {
  	//se der erro

    if (!attributes || !aircraft_ht) {
        printf("ERRO1");
        return;
    }

    if(validate_datetime_value(aircraft[3])) return;
    Datetme* year = create_datetime(attributes[3], YEAR)

	Reservation* reservation = create_reservation(attributes[0],
                                     attributes[1],
                                     attributes[2],
                                     attributes[3],
                                     atoi(attributes[4]),
                                     atoi(attributes[5]),
                                    );
    if (!reservation){
        printf("ERRO");
        return;
    }
  	add_reservation(reservation_ht, reservation);
}
