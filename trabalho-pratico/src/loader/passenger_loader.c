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

void construct_passenger(char **attributes, GHashTable* ht, FILE* errors_file, int len) {
   	if (1 /* validate_passenger() */ ){
        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<len-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    Gender gender = string_to_gender(attributes[5]);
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
        printf("ERRO");
        return;
    }
  	add_passenger(ht, passenger);
}
