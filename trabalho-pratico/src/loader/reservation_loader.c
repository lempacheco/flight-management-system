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

/*
    char reservation_id[11]; // 'R' followed by 9 digits
    char* flight_ids[8]; //max of 2 flight ids
    char document_number[10]; // 9 digits
    char seat[4]; // 2 digits folowed by 1 char
    float price;
    int extra_luggage; // 1 or 0
    int priority_boarding; //1 ou 0;
    const char* qr_code;
*/

int validate_reservation(char **attributes, int size_attributes, GHashTable* passenger_ht, GHashTable* flight_ht) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;


    return (validate_reservation_id(attributes[0]) &&
            validate_reservation_flight_ids(attributes[1]) &&
            validate_passenger_document_number(attributes[2]) &&
            validate_reservation_seat(attributes[3]) &&
            validate_reservation_extra_luggage(attributes[5]) &&
            validate_reservation_priority_boarding(attributes[6])&&
            validate_reservation_valid_flights(attributes[1], flight_ht)&&
            validate_reservation_valid_passengers( attributes[2], passenger_ht)
          );
}

void construct_reservation(char **attributes, GHashTable* reservation_ht,GHashTable* passenger_ht, GHashTable* flight_ht, FILE* errors_file, int size_attributes) {
  	int valid = validate_reservation(attributes, size_attributes, passenger_ht, flight_ht);

    if (!valid) {

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    char** flight_ids= string_to_reservation_flight_ids(attributes[1]);

    if (!flight_ids) {
        fprintf(stderr, "ERROR: no memory for flight_ids\n");
        return;
    }

    int extra_luggage = string_to_bool(attributes[5]);
    int priority_boarding = string_to_bool(attributes[6]);

	Reservation* reservation = create_reservation(attributes[0],
                                     flight_ids,
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     extra_luggage,
                                     priority_boarding,
                                     attributes[7]
                                    );

    int i;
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
