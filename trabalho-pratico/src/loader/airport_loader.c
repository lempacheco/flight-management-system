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

void construct_airport(char **attributes, GHashTable* airport_ht) {
  	//se der erro

    if (!attributes || !airport_ht) {
        printf("ERRO1");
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
  	add_airport(airport_ht, airport);
}
