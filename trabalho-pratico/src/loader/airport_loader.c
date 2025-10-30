#include "../../include/loader/airport_loader.h"

GHashTable* airport_ht_new(){
    GHashTable* airport_ht = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify)destroy_airport
    );
    return airport_ht;
}

void add_airport(GHashTable* airport_ht, Airport* airport){
	char* id = g_strdup(get_airport_code(airport));
	g_hash_table_insert(airport_ht, id, airport);
}

int validate_airport(char code[], const char* latitude, const char* longitude, char icao[], AirportTypes type){

    if(!validate_code(code) && !validate_latitude_longitude(latitude) && !validate_latitude_longitude(longitude) && !validate_icao(icao) && type==error) return 1;
    else return 0;
}

void construct_airport(char **attributes, GHashTable* ht, FILE* errors_file, int len) {
   	if (!validate_airport(attributes[0], attributes[4], attributes[5], attributes[6], string_to_airport_type(attributes[7]))
        && (!(atof(attributes[4])>=-90 && atof(attributes[4])<=90)) &&  (!(atof(attributes[5])>=-180 && atof(attributes[5])<=180))){

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<len-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

	Airport* airport = create_airport(attributes[0],
                                     attributes[1],
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     atof(attributes[5]),
                                     attributes[6],
                                     string_to_airport_type(attributes[7])
                                    );
    if (!airport){
        printf("ERRO");
        return;
    }
  	add_airport(ht, airport);
}
