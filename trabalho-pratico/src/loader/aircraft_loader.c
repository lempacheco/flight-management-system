#include "../../include/loader/aircraft_loader.h"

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
	char* id = g_strdup(get_aircraft_identifier(aircraft));
	g_hash_table_insert(aircraft_ht, id, aircraft);
}

int validate_aircraft(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return (validate_datetime_value(attributes[3], YEAR));
}

void construct_aircraft(char **attributes, GHashTable* aircraft_ht, FILE* errors_file, int size_attributes) {

       	if (validate_aircraft(attributes, size_attributes)){
            fprintf(errors_file, "\"");
            int i;
            for (i=0; i<size_attributes-1; i++){
                fprintf(errors_file, "%s\",\"", attributes[i]);
            }
            fprintf(errors_file, "%s", attributes[i]);
            fprintf(errors_file, "\"\n");
            return;
    }

    if (!attributes || !aircraft_ht) {
        printf("ERRO1");
        return;
    }

    if(!validate_datetime_value(attributes[3], YEAR)) return;
    Datetime* year = create_datetime(attributes[3], YEAR);

	Aircraft* aircraft = create_aircraft (attributes[0],
                                          attributes[1],
                                          attributes[2],
                                          year,
                                          atoi(attributes[4]),
                                          atoi(attributes[5])
                                         );
    if (!aircraft){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_aircraft(aircraft_ht, aircraft);
}
