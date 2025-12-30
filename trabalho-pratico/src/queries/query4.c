#include "../../include/queries/query4.h"


typedef struct passengerspent{
    char* doc;
    float total;
} PassengerSpent;

typedef struct top10{
    PassengerSpent items[10];
    int size;
} Top10;

void insert_top10(Top10* top, char* doc, float total){
    if (top->size == 10) {
        PassengerSpent* last = &top->items[9];
        if (total < last->total) return;
        if (total == last->total && strcmp(doc, last->doc) > 0) return;
    }

    int pos = 0;
    int r = 0;

    while (pos < top->size && r == 0) {
        if (total > top->items[pos].total) r = 1;
        else if (total == top->items[pos].total &&
                 strcmp(doc, top->items[pos].doc) < 0) r = 1;
        else pos++;
    }

    if (top->size < 10) top->size++;

    for (int i = top->size - 1; i > pos; i--) {
        top->items[i] = top->items[i - 1];
    }

    top->items[pos].doc   = doc;
    top->items[pos].total = total;
}


int cmp_week_with_filters(char* week, Datetime* filter_d1, Datetime* filter_d2){
    if (!filter_d1 || !filter_d2) return 1; // sem filtros - aceita tudo

    // week_start = domingo
    Datetime* week_start = create_datetime(week, DATE);
    if (!week_start) return 0;

    // calcular week_end = domingo + 6 dias
    int year  = get_year(week_start);
    int month = get_month(week_start);
    int day   = get_day(week_start);

    struct tm TM;
    memset(&TM, 0, sizeof(struct tm));
    TM.tm_year = year - 1900;
    TM.tm_mon  = month - 1;
    TM.tm_mday = day + 6;   // domingo + 6 = sábado
    TM.tm_hour = 12;

    if (mktime(&TM) == (time_t)-1) {
        destroy_datetime(week_start);
        return 0;
    }

    char buf[20];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             TM.tm_year + 1900,
             TM.tm_mon + 1,
             TM.tm_mday);

    Datetime* week_end = create_datetime(buf, DATE);
    if (!week_end) {
        destroy_datetime(week_start);
        return 0;
    }

    // se week_start > fd2   semana depois do intervalo - descarta
    int cmp_start_fd2 = datetime_cmp(week_start, filter_d2);
    // se week_end < fd1     semana antes do intervalo - descarta
    int cmp_end_fd1   = datetime_cmp(week_end,   filter_d1);

    destroy_datetime(week_start);
    destroy_datetime(week_end);

    if (cmp_start_fd2 > 0 || // week_start > fd2
        cmp_end_fd1   < 0   // week_end   < fd1
        ) {
        return 0; // descarta
    }

    return 1; // há interseção → não descarta
}

void query4 (ReservationManager* reservation_manager, PassengerManager* passenger_manager, Datetime* fd1, Datetime* fd2, Passenger** passenger_result, int* count_top_10) {
    if (!reservation_manager || !passenger_manager) return;

    GHashTable* count_passengers = g_hash_table_new_full(g_str_hash,
                                                         g_str_equal,
                                                         g_free,
                                                         g_free);

    GHashTableIter iter1;
    gpointer week_key, week_table_value;

    GHashTable* total_per_week = get_total_per_week(reservation_manager);

    g_hash_table_iter_init(&iter1, total_per_week);

    while(g_hash_table_iter_next(&iter1, &week_key, &week_table_value)) {
        char* week = (char*) week_key;

        int disc = cmp_week_with_filters(week, fd1, fd2);
        // não discarta
        if (disc == 1) {

            Top10 top;
            top.size = 0;

            GHashTableIter iter2;
            gpointer doc_key, total_value;

            GHashTable* week_table = week_table_value;

            g_hash_table_iter_init(&iter2, week_table);

            while(g_hash_table_iter_next(&iter2, &doc_key, &total_value)){
                insert_top10(&top, doc_key, *(float*)total_value);
            }

            for(int i=0; i<top.size; i++){
                char* doc = top.items[i].doc;
                int* count = g_hash_table_lookup(count_passengers, doc);
                if(!count){
                    count = g_new(int,1);
                    *count = 1;
                    g_hash_table_insert(count_passengers, g_strdup(doc), count);
                } else (*count)++;
            }
        }
    }

    int max = -1;
    char* best_doc = NULL;

    GHashTableIter iter3;
    gpointer doc, value;
    g_hash_table_iter_init(&iter3, count_passengers);

    while(g_hash_table_iter_next(&iter3, &doc, &value)){
        int c = *(int*)value;
        if(best_doc == NULL || c>max || (c==max && strcmp(doc, best_doc) <0)){
            max = c;
            best_doc = doc;
        }
    }

    if (best_doc){
        *passenger_result = get_passenger_by_id(passenger_manager, best_doc);
        *count_top_10 = max;
    }

    g_hash_table_destroy(count_passengers);

}
