#include "../../include/queries/query2.h"

typedef struct aircraftList {
    Aircraft* aircraft;
    int flight_count;
} AircraftList;

Query2Result query2(AircraftManager* aircraft_manager, FlightManager* flight_manager, int n, char* manufacturer){
    Query2Result result;

    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);
    GList* values = g_hash_table_get_values(flight_ht);
    GHashTable* aircraft_ht = get_all_aircrafts_by_id(aircraft_manager);

    // Agora só destruímos KEYS automaticamente, não os valores
    GHashTable* q2_data = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);

    int count = make_aircraft_list_hash_table(values, q2_data, aircraft_ht, manufacturer);

    // já não precisamos mais da lista de flights
    g_list_free(values);

    if (count == 0 || count < n) {
        // nada para imprimir -> "\n"
        result.results = NULL;
        result.valid = 0;

        g_hash_table_destroy(q2_data);
        return result;
    }

    GArray* results_array = g_array_new(FALSE, FALSE, sizeof(AircraftList*));
    g_hash_table_foreach(q2_data, create_array, results_array);

    g_array_sort(results_array, compare_flight_count_and_identifier);

    // hash table já não é necessária (só guardava os AircraftList*)
    g_hash_table_destroy(q2_data);

    result.results = results_array;
    result.valid = 1;

    return result;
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


int aircraft_list_insert(GHashTable* aircraft_list, Aircraft* aircraft)
{
    const char* identifier = get_aircraft_identifier(aircraft);

    AircraftList* a = g_hash_table_lookup(aircraft_list, identifier);
    if (a != NULL) {
        a->flight_count++;
        return 0;
    } else {
        AircraftList* new_aircraft = g_new(AircraftList, 1);
        new_aircraft->aircraft     = aircraft;
        new_aircraft->flight_count = 1;

        char* key = g_strdup(identifier);

        g_hash_table_insert(aircraft_list, key, new_aircraft);
        return 1;
    }
}

void create_array(__attribute__ ((unused)) gpointer key,
                  gpointer value,
                  gpointer user_data)
{
    GArray* array      = (GArray*) user_data;
    AircraftList* item = (AircraftList*) value;
    g_array_append_val(array, item);
}

gint compare_flight_count_and_identifier(gconstpointer a, gconstpointer b)
{
    const AircraftList* results1 = *(const AircraftList* const*) a;
    const AircraftList* results2 = *(const AircraftList* const*) b;

    if (results1->flight_count > results2->flight_count)
        return -1;
    else if (results1->flight_count < results2->flight_count)
        return 1;

    return g_strcmp0(get_aircraft_identifier(results1->aircraft),
                     get_aircraft_identifier(results2->aircraft));
}