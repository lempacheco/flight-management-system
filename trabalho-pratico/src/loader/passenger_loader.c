#include "../../include/loader/passenger_loader.h"

GHashTable* passenger_ht_new(){
    GHashTable* passenger_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_passenger
    );
    return passenger_ht;
}

void add_passenger(GHashTable* passenger_ht, Passenger* passenger){
	char* id = g_strdup(get_passenger_doc_number(passenger));
	g_hash_table_insert(passenger_ht, id, passenger);
}

/*
	char documentNumber[10]; // 9 digits + '\0'
	char* firstName;
	char* lastName;
	Datetime* dob;
	char* nationality;
	Gender gender;
	char* email;
	char* phone; // or static array
	char* address;
	char* photo; // path
*/

int validate_passenger(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_document_number(attributes[0]) &&
            validate_datetime_value(attributes[3], DATE) &&
            validate_email(attributes[6]) &&
            validate_gender(attributes[5])
           );
}

void construct_passenger(char **attributes, GHashTable* passenger_ht, FILE* errors_file, int size_attributes) {

    Gender gender = string_to_gender(attributes[5]);
    int valid = validate_passenger(attributes, size_attributes);

   	if (!valid){
        fprintf(errors_file, "\"document number\",\"first name\",\"last name\",\"dob\",\"nationality\",\"gender\",\"email\",\"phone\",\"address\",\"photo\"");
        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    Datetime* date = create_datetime(attributes[3], DATE);

	Passenger* passenger = create_passenger(
									attributes[0],
                                    attributes[1],
                                    attributes[2],
                                    date,
                                    attributes[4],
                                    gender,
                                    attributes[6],
                                    attributes[7],
                                    attributes[8],
                                    attributes[9]
                                	);
    if (!passenger){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_passenger(passenger_ht, passenger);
}
