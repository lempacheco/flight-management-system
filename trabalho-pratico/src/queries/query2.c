#include "../../include/queries/query2.h"

typedef struct aircraft_list {
    Aircraft* aircraft;
    int flight_count;
} Aircraft_list;

void query2(GHashTable* aircraft_ht, GHashTable* flight_ht, int n, char* manufacturer, const char* result_path){
    GList* values = g_hash_table_get_values(flight_ht);
    GHashTable* q2_data = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);

    int count = make_aircraft_list_hash_table(values, q2_data, aircraft_ht, manufacturer);
    if (count==0) write_query2(NULL,NULL,1);

    GArray* results = g_array_new(FALSE, FALSE, sizeof(Aircraft_list*));
    g_hash_table_foreach(q2_data,create_array, results);

    g_array_sort(results,compare_identifier);
    g_array_sort(results, compare_flight_count);

    write_query2(results, result_path, n);

    g_list_free(values);
    g_array_free(results,TRUE);
    g_hash_table_destroy(q2_data);
}

int make_aircraft_list_hash_table(GList* values, GHashTable* q2_data, GHashTable* aircraft_ht, char* manufacturer){
    int count = 0;

    for (; values!=NULL; values = values->next) {
        Flight* f = values->data;
        char* aircraft_identifier = get_flight_aircraft(f);
        Aircraft* a = (Aircraft*)g_hash_table_lookup(aircraft_ht, aircraft_identifier);
        if(manufacturer!=NULL){
            if (strcmp(get_aircraft_manufacturer(a),manufacturer)==0){
                aircraft_list_insert(q2_data, a);
                count++;
            }
        }
        else {
            aircraft_list_insert(q2_data, a); 
            count++;
        }
    }
    return count;
}

void aircraft_list_insert(GHashTable* aircraft_list, Aircraft* aircraft){
    const char* identifier = get_aircraft_identifier(aircraft);
    
    Aircraft_list* a = g_hash_table_lookup(aircraft_list, identifier);
    if(a != NULL){
        a->flight_count++;
    }
    else {
        Aircraft_list* new_aircraft = g_new(Aircraft_list, 1);
        new_aircraft->aircraft = aircraft;
        new_aircraft->flight_count = 1;
        g_hash_table_insert(aircraft_list, (gpointer)identifier, new_aircraft);
    }
}

void create_array(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    GArray* array = (GArray*) user_data;
    Flight* f = (Flight*) value; 
    g_array_append_val(array, f);
}

gint compare_identifier(gconstpointer a, gconstpointer b) {
    const Aircraft_list *results1 = (const Aircraft_list*) a;
    const Aircraft_list *results2 = (const Aircraft_list*) b;
    return g_strcmp0(get_aircraft_identifier(results1->aircraft), get_aircraft_identifier(results2->aircraft));
}

gint compare_flight_count(gconstpointer a, gconstpointer b) {
    const Aircraft_list* results1 = (const Aircraft_list*) a;
    const Aircraft_list* results2 = (const Aircraft_list*) b;

    if (results1->flight_count < results2->flight_count)
        return -1;
    else if (results1->flight_count > results2->flight_count)
        return 1;
    else
        return 0;
}

void write_query2(GArray* results, const char* result_path, int n){
    FILE* file = fopen(result_path, "w");
    int i;

    if (!results){
        fprintf(file, "\n");
        fclose(file);
        return;
    }

    for (i=0;i<n;i++){
        Aircraft_list* index = g_array_index(results, Aircraft_list*, i);

        const char* identifier = get_aircraft_identifier(index->aircraft);
        const char* manufacturer = get_aircraft_identifier(index->aircraft);
        const char* model = get_aircraft_model(index->aircraft);
        const int flight_count = index->flight_count;

        fprintf(file, "%s,%s,%s,%d\n", identifier, manufacturer, model, flight_count);
    }

    fclose(file);
}