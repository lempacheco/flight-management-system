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

