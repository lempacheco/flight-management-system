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

int validate_reservation(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_reservation_id(attributes[0])
    && validate_document_number(attributes[2])
    );
}

void construct_reservation(char **attributes, GHashTable* reservation_ht, FILE* errors_file, int size_attributes) {
  	char** flight_ids= string_to_reservation_flight_ids(attributes[1]);

    if (!flight_ids) {
        fprintf(stderr, "ERROR: no memory for flight_ids\n");
        return;
    }

    int extra_luggage = atoi(attributes[5]);
    int priority_boarding = atoi(attributes[6]);
    int i;

    if (validate_reservation(attributes, size_attributes)&& validate_flight_ids(flight_ids) && validate_seat(attributes[3]) && validate_extra_luggage(extra_luggage) && validate_priority_boarding(priority_boarding)) {
        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

	Reservation* reservation = create_reservation(attributes[0],
                                     flight_ids,
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     extra_luggage,
                                     priority_boarding,
                                     attributes[7]
                                    );

    for(i=0; i<2; i++){
        if(flight_ids[i]!= NULL){
            free(flight_ids[i]);
        }
    }
    free(flight_ids);
    
    if (!reservation){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_reservation(reservation_ht, reservation);
}
