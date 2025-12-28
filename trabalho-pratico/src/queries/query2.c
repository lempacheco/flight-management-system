#include "../../include/queries/query2.h"
#include "glib.h"

typedef struct aircraft_list {
    Aircraft* aircraft;
    int flight_count;
} Aircraft_list;

typedef struct q2{
    GHashTable* q2_data;
    GHashTable* aircraft_ht;
    char* manufacturer;
} Q2;

typedef struct topn {
    Aircraft_list** items;
    int size;
    int n; // N
} TopN;


void query2(AircraftManager* aircraft_manager, FlightManager* flight_manager, int n, char* manufacturer, int* len, Aircraft*** result_aircrafts, int** result_flight_counts){
    if (!len || !result_aircrafts || !result_flight_counts) return;

    *len = 0;
    *result_aircrafts = NULL;
    *result_flight_counts = NULL;

    if(!aircraft_manager || !flight_manager) return;

    GHashTable* q2_data = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        g_free
    );
    Q2  q2;
    q2.manufacturer = manufacturer;
    q2.aircraft_ht = get_all_aircrafts_by_id(aircraft_manager);
    q2.q2_data = q2_data;

    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);

    g_hash_table_foreach(flight_ht, accumulate_flight_for_q2, &q2);

    TopN topn;
    topn.n = n;
    topn.size     = 0;
    topn.items    = g_new(Aircraft_list*, n);

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, q2_data);

    while (g_hash_table_iter_next(&iter, &key, &value)) {
        Aircraft_list* aircraft_list = value;
        insert_topN(&topn, aircraft_list);
    }

    if (topn.size == 0) { // sem resultados
        g_free(topn.items);
        g_hash_table_destroy(q2_data);
        return;
    }

    *len = topn.size;
    *result_aircrafts = malloc(topn.size*sizeof(Aircraft*));
    *result_flight_counts = malloc(topn.size*sizeof(int));
    for (int i=0;i<topn.size;i++){
/*         Aircraft_list* index = g_array_index(results, Aircraft_list*, i); */
        (*result_aircrafts)[i] = topn.items[i]->aircraft;
        (*result_flight_counts)[i] = topn.items[i]->flight_count;
    }

    g_free(topn.items);
    g_hash_table_destroy(q2_data);

}

/* void query2(AircraftManager* aircraft_manager, FlightManager* flight_manager, int n, char* manufacturer, int* len, Aircraft*** result_aircrafts, int** result_flight_counts){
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
    g_hash_table_foreach(q2_data,create_array, results);

    g_array_sort(results,compare_flight_count_and_identifier);

    *len = n;
    *result_aircrafts = malloc(n*sizeof(Aircraft*));
    *result_flight_counts = malloc(n*sizeof(int));
    for (i=0;i<n;i++){
        Aircraft_list* index = g_array_index(results, Aircraft_list*, i);
        (*result_aircrafts)[i] = index->aircraft;
        (*result_flight_counts)[i] = index->flight_count;
    }

    g_list_free(values);
    g_hash_table_destroy(q2_data);
} */

void accumulate_flight_for_q2(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    Flight* f = value;
    Q2* q2 = user_data;

    if (get_flight_status(f) == CANCELLED) return;

    char* aircraft_identifier = get_flight_aircraft(f);
    if(!aircraft_identifier) return;
    Aircraft* a = g_hash_table_lookup(q2->aircraft_ht, aircraft_identifier);
    if (!a) return;

    if (q2->manufacturer != NULL){
        char* manufacturer = get_aircraft_manufacturer(a);
        if(!manufacturer || strcmp(manufacturer, q2->manufacturer) != 0) return;
    }

    aircraft_list_insert(q2->q2_data, a);
}

/* int make_aircraft_list_hash_table(GList* values, GHashTable* q2_data, GHashTable* aircraft_ht, char* manufacturer){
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
} */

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

/* void create_array(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    GArray* array = (GArray*) user_data;
    Aircraft_list* f = (Aircraft_list*) value;
    g_array_append_val(array, f);
} */

int aircraft_cmp(Aircraft_list* a, Aircraft_list* b){
    if (a->flight_count > b->flight_count)
        return -1;
    else if (a->flight_count < b->flight_count)
        return 1;

    return g_strcmp0(get_aircraft_identifier(a->aircraft),
                     get_aircraft_identifier(b->aircraft));
}

void insert_topN(TopN* topn, Aircraft_list* aircraft_list){

    if (topn->size < topn->n){
        int pos = topn->size;

        while(pos>0 && aircraft_cmp(aircraft_list, topn->items[pos-1]) <0){
            topn->items[pos] = topn->items[pos-1];
            pos--;
        }
        topn->items[pos] = aircraft_list;
        topn->size++;
        return;
    }


    Aircraft_list* last = topn->items[topn->size-1];
    if(aircraft_cmp(aircraft_list, last)>=0)return;

    int pos = topn->size-1;
    while(pos>0 && aircraft_cmp(aircraft_list, topn->items[pos-1])<0){
        topn->items[pos] = topn->items[pos-1];
        pos--;
    }

    topn->items[pos] = aircraft_list;

}

/* gint compare_flight_count_and_identifier(gconstpointer a, gconstpointer b) {
    const Aircraft_list* results1 = *(const Aircraft_list* const*) a;
    const Aircraft_list* results2 = *(const Aircraft_list* const*) b;


    if (results1->flight_count > results2->flight_count)
        return -1;
    else if (results1->flight_count < results2->flight_count)
        return 1;

    return g_strcmp0(get_aircraft_identifier(results1->aircraft),
                     get_aircraft_identifier(results2->aircraft));
}
 */