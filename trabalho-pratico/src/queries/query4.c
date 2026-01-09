#include "../../include/queries/query4.h"

#include <glib.h>
#include <stdio.h>
#include "time.h"
#include "../../include/loader/loader.h"
#include "../../include/models/datetime.h"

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


/* helper: converte char em inteiro AAAAMMDD */
int date_to_key(char d[]) {
    if (d[0] == '\0') return 0;

    int y = get_year(d);
    int m = get_month(d);
    int day = get_day(d);
    return y * 10000 + m * 100 + day;
}

/* helper: converte string "YYYY-MM-DD" em inteiro AAAAMMDD */
int week_string_to_key(const char *week) {
    int y, m, d;
    if (!week) return 0;
    if (sscanf(week, "%d-%d-%d", &y, &m, &d) != 3) return 0;
    return y * 10000 + m * 100 + d;
}

int cmp_week_with_filters(char* week, char filter_d1[], char filter_d2[]){
    // Sem filtros -> aceita todas as semanas
    if (!filter_d1 || filter_d1[0] == '\0') return 1;
    if (!filter_d2 || filter_d2[0] == '\0') return 1;

    if (!week || !*week) return 0;

    // week_start é o próprio "week" (domingo dessa semana)
    int week_start_key = week_string_to_key(week);
    if (!week_start_key) return 0;

    // calcular week_end = domingo + 6 dias (sábado), via struct tm
    int y, m, d;
    if (sscanf(week, "%d-%d-%d", &y, &m, &d) != 3) return 0;

    struct tm TM;
    memset(&TM, 0, sizeof(TM));
    TM.tm_year = y - 1900;
    TM.tm_mon  = m - 1;
    TM.tm_mday = d + 6;     // domingo + 6 = sábado
    TM.tm_hour = 12;

    if (mktime(&TM) == (time_t)-1) return 0;

    int week_end_key =
        (TM.tm_year + 1900) * 10000 +
        (TM.tm_mon + 1)      * 100 +
        TM.tm_mday;

    int fd1_key = date_to_key(filter_d1);
    int fd2_key = date_to_key(filter_d2);

    if (!fd1_key || !fd2_key) return 0;

    // [week_start, week_end] ∩ [fd1, fd2] ≠ ∅  <=>  !(week_start > fd2 || week_end < fd1)
    if (week_start_key > fd2_key) return 0; // semana começa depois do fim -> descarta
    if (week_end_key   < fd1_key) return 0; // semana acaba antes do início -> descarta

    return 1; // há interseção -> considera a semana inteira
}

void query4 (ReservationManager* reservation_manager, PassengerManager* passenger_manager, char fd1[], char fd2[], Passenger** passenger_result, int* count_top_10) {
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
