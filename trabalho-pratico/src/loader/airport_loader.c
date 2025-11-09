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

/*
code = attributes[0]
name = attributes[1]
city = attributes[2]
country = attributes[3]
lati = attributes[4]
long = attributes[5]
icao = attributes[6]
type = attributes[7]
 */

int validate_airport(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_airport_code(attributes[0]) &&
            validate_latitude_longitude(attributes[4]) &&
            validate_latitude_longitude(attributes[5])  &&
            validate_icao(attributes[6]) &&
            validate_airport_type(attributes[7])
            );
}

// len -> max_tokens
void construct_airport(char **attributes, GHashTable* airport_ht, FILE* errors_file, int size_attributes) {
    // if the line contains an error
    int valid = validate_airport(attributes, size_attributes);

    float lat = atof(attributes[4]);
    float lon = atof(attributes[5]);

    if (!valid || lat < -90 || lat > 90 || lon < -180 || lon > 180) {

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    AirportTypes type = string_to_airport_type(attributes[7]);
	Airport* airport = create_airport(attributes[0],
                                     attributes[1],
                                     attributes[2],
                                     attributes[3],
                                     lat,
                                     lon,
                                     attributes[6],
                                     type
                                    );
    if (!airport){
        printf("ERROR: unallocated memory");
        return;
    }

  	add_airport(airport_ht, airport);
}
