#include "../../include/queries/query2.h"
#include "glib.h"

/* typedef struct aircraft_list {
    Aircraft* aircraft;
    int flight_count;
} Aircraft_list;

typedef struct q2{
    GHashTable* q2_data;
    GHashTable* aircraft_ht;
    char* manufacturer;
} Q2;
*/

typedef struct topn {
    Aircraft** items;
    int size;
    int n; // N
} TopN;


void query2(AircraftManager* aircraft_manager, int n, char* manufacturer, int* len, Aircraft*** result_aircrafts, int** result_flight_counts){
    if (!len || !result_aircrafts || !result_flight_counts) return;

    *len = 0;
    *result_aircrafts = NULL;
    *result_flight_counts = NULL;

    if(!aircraft_manager || n<=0) return;

    GHashTable* aircraft_ht = get_all_aircrafts_by_id(aircraft_manager);
    if (!aircraft_ht) return;

    TopN topn;
    topn.n = n;
    topn.size = 0;
    topn.items = g_new(Aircraft*, n);

    GHashTableIter iter;
    gpointer key, value;
    g_hash_table_iter_init(&iter, aircraft_ht);

    int insert_ok;
    int count;
    const char* manuf;

    while (g_hash_table_iter_next(&iter, &key, &value)) {
        Aircraft* aircraft = value;
        insert_ok = 1;

        if (!aircraft) insert_ok = 0;

        if(insert_ok){
            count = get_aircraft_q2_flight_count(aircraft);
            if (count<=0) insert_ok = 0;
        }
        if (manufacturer != NULL && insert_ok){
            manuf = get_aircraft_manufacturer(aircraft);
            if (!manuf || strcmp(manuf, manufacturer) != 0) insert_ok = 0;

        }
        if (insert_ok){
            insert_topN(&topn, aircraft);
        }

    }

    if (topn.size == 0) { // sem resultados
        g_free(topn.items);
        return;
    }

    *len = topn.size;
    *result_aircrafts = malloc(topn.size*sizeof(Aircraft*));
    *result_flight_counts = malloc(topn.size*sizeof(int));
    for (int i=0;i<topn.size;i++){
        (*result_aircrafts)[i] = topn.items[i];
        (*result_flight_counts)[i] = get_aircraft_q2_flight_count(topn.items[i]);
    }
    g_free(topn.items);
}

int aircraft_cmp(Aircraft* a, Aircraft* b){
    if(!a || !b) return 0;

    int flight_count_a = get_aircraft_q2_flight_count(a);
    int flight_count_b = get_aircraft_q2_flight_count(b);

    if (flight_count_a>flight_count_b) return -1;
    if (flight_count_a<flight_count_b) return 1;

    return g_strcmp0(get_aircraft_identifier(a),
                     get_aircraft_identifier(b));
}

void insert_topN(TopN* topn, Aircraft* a){

    if (topn->size < topn->n){
        int pos = topn->size;

        while(pos>0 && aircraft_cmp(a, topn->items[pos-1])<0){
            topn->items[pos] = topn->items[pos-1];
            pos--;
        }
        topn->items[pos] = a;
        topn->size++;
        return;
    }


    Aircraft* last = topn->items[topn->size-1];
    if(aircraft_cmp(a, last)>=0)return;

    int pos = topn->size-1;
    while(pos>0 && aircraft_cmp(a, topn->items[pos-1])<0){
        topn->items[pos] = topn->items[pos-1];
        pos--;
    }

    topn->items[pos] = a;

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
} */

/* void accumulate_flight_for_q2(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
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
} */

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

/* int aircraft_list_insert(GHashTable* aircraft_list, Aircraft* aircraft){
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
 */
/* void create_array(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    GArray* array = (GArray*) user_data;
    Aircraft_list* f = (Aircraft_list*) value;
    g_array_append_val(array, f);
} */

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