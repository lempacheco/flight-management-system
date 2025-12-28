#include "../../include/queries/query2.h"
#include "glib.h"

typedef struct aircraft_list {
    Aircraft* aircraft;
    int flight_count;
} Aircraft_list;

void query2(AircraftManager* aircraft_manager, FlightManager* flight_manager, int n, char* manufacturer, int* len, Aircraft*** result_aircrafts, int** result_flight_counts){
    if (!len || !result_aircrafts || !result_flight_counts) return;

    int count = 0, i;
    GHashTable* aircraft_ht = get_all_aircrafts_by_id(aircraft_manager);
    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);

    GList* values = NULL;
    values = g_hash_table_get_values(flight_ht);
    GHashTable* q2_data = NULL;
    q2_data = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);

    count = make_aircraft_list_hash_table(values, q2_data, aircraft_ht, manufacturer);
    if (count==0 || count < n) {
        *result_aircrafts = NULL;
        result_flight_counts = NULL;
        *len = 0;
        g_list_free(values);
        g_hash_table_destroy(q2_data);
        return; }

    GArray* results = g_array_new(FALSE, FALSE, sizeof(Aircraft_list*));
    g_hash_table_foreach(q2_data,create_array_aircraft_list, results);

    g_array_sort(results,compare_flight_count_and_identifier);

    *len = n;
    *result_aircrafts = malloc(n*sizeof(Aircraft*));
    *result_flight_counts = malloc(n*sizeof(int));
    for (i=0;i<n;i++){
        Aircraft_list* index = g_array_index(results, Aircraft_list*, i);
        (*result_aircrafts)[i] = index->aircraft;
        (*result_flight_counts)[i] = index->flight_count;
    }

    g_array_free(results,TRUE); 
    g_list_free(values);
    g_hash_table_destroy(q2_data);
}

int make_aircraft_list_hash_table(GList* values, GHashTable* q2_data, GHashTable* aircraft_ht, char* manufacturer){
    int count = 0;

    for (; values!=NULL; values = values->next) {
        Flight* f = values->data;
        const char* aircraft_identifier = get_flight_aircraft(f);
        if (get_flight_status(f)==CANCELLED){}
        else if(manufacturer!=NULL){
            Aircraft* a = (Aircraft*)g_hash_table_lookup(aircraft_ht, aircraft_identifier);
            if (strcmp(get_aircraft_manufacturer(a),manufacturer)==0){
                if(aircraft_list_insert(q2_data, a))
                count++;
            }
        }
        else {
            Aircraft* a = (Aircraft*)g_hash_table_lookup(aircraft_ht, aircraft_identifier);
            if(aircraft_list_insert(q2_data, a))
            count++;
        }
    }
    return count;
}

int aircraft_list_insert(GHashTable* aircraft_list, Aircraft* aircraft){
    const char* identifier = get_aircraft_identifier(aircraft);

    Aircraft_list* a = g_hash_table_lookup(aircraft_list, identifier);
    if(a != NULL){
        a->flight_count++;
        return 0;
    }
    else {
        Aircraft_list* new_aircraft = g_new(Aircraft_list, 1);
        new_aircraft->aircraft = aircraft;
        new_aircraft->flight_count = 1;

        char* key = g_strdup(identifier);

        g_hash_table_insert(aircraft_list, key, new_aircraft);
        return 1;
    }
}

void create_array_aircraft_list(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    GArray* array = (GArray*) user_data;
    Aircraft_list* f = (Aircraft_list*) value;
    g_array_append_val(array, f);
}

gint compare_flight_count_and_identifier(gconstpointer a, gconstpointer b) {
    const Aircraft_list* results1 = *(const Aircraft_list* const*) a;
    const Aircraft_list* results2 = *(const Aircraft_list* const*) b;


    if (results1->flight_count > results2->flight_count)
        return -1;
    else if (results1->flight_count < results2->flight_count)
        return 1;

    return g_strcmp0(get_aircraft_identifier(results1->aircraft),
                     get_aircraft_identifier(results2->aircraft));
}
