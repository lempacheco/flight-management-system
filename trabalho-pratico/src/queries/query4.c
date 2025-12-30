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
    if(!filter_d1 || !filter_d2) return 1; // without filters

    Datetime* week_datetime = create_datetime(week, DATE);
    int cmp1 = datetime_cmp(week_datetime, filter_d1);
    int cmp2 = datetime_cmp(week_datetime, filter_d2);

    destroy_datetime(week_datetime);

    // cmp1 == 1 && cmp2 == 2
    if (cmp1 == 2 || cmp2 == 1 || cmp1 == -1 || cmp2 == -1) return 0; // discarta
    else return 1; // não discarta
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

/*
	if (!reservation || !q4data || !q4data->flight_manager) return;

	// preciso do departure

	char** fids = get_reservation_flight_ids(reservation);
	if (!fids) return;

	char* fid = fids[0];

	if (fid != NULL){
		Flight* flight = get_flight_by_id(q4data->flight_manager, fid);
		if (!flight) return;
		// departure
		Datetime* departure = get_flight_departure(flight);
		if (!departure) return;

		// domingo da semana = key
		char* week_key = get_week_by_datetime(departure);
		if (!week_key) return;

		// adicionar na hash table desta semana o doc + gasto
    	GHashTable *perPassenger = g_hash_table_lookup(q4data->totalPerWeek, week_key);
		if (!perPassenger) {
			perPassenger = g_hash_table_new_full(
            	g_str_hash,
            	g_str_equal,
            	g_free,
            	g_free
        	);
        	g_hash_table_insert(q4data->totalPerWeek, week_key, perPassenger);
    	} else free(week_key);


		char* doc_number = get_reservation_document_number(reservation);
		float price = get_reservation_price(reservation);

		float* total = g_hash_table_lookup(perPassenger, doc_number);
		if (!total){
			total = g_new0(float, 1); //o que faz isso?
			*total = price;
			g_hash_table_insert(perPassenger,  g_strdup(doc_number), total);
		} else *total = *total + price;

	}
}

// constroi a hash table das semanas
GHashTable* buid_total_per_week(FlightManager* flight_manager, ReservationManager* reservation_manager){
    if (!flight_manager || !reservation_manager) return NULL;

    GHashTable* reservation_ht = get_all_reservations_by_id(reservation_manager);
    if (!reservation_ht) return NULL;

    Q4Data q4data;
    q4data.flight_manager = flight_manager;
    q4data.totalPerWeek   = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        (GDestroyNotify) g_hash_table_destroy
    );

    g_hash_table_foreach(reservation_ht,
                         accumulate_passenger_by_week_and_price,
                         &q4data);

    return q4data.totalPerWeek;
}


// TOP 10
// Calcular o top 10 através da hash table das semanas

typedef struct passengerspent{
    char  *doc_number;
    float total;
} PassengerSpent;

typedef struct top10week {
    PassengerSpent items[10];
    int size;
} Top10Week;

// array ordenado com 10 elementos
void insert_top10 (Top10Week *top, const char *doc, float total){

	if (top->size == 10){
		PassengerSpent* last = &top->items[top->size - 1];

		if(total < last->total) return;

		if (total == last->total && strcmp(doc, last->doc_number) > 0) return;

	}

	int pos = 0, r = 0;
	while(pos<top->size && r==0){
		PassengerSpent* cur = &top->items[pos];

		if(total > cur->total) r=1;
		else if (total < cur->total) pos++;
		else if (total == cur->total && strcmp(doc, cur->doc_number) < 0) r=1;
	}

	// inserir na pos
	if(top->size < 10){
		top->size++;
	}

    for (int i = top->size - 1; i > pos; i--) {
        top->items[i] = top->items[i - 1];
    }

    top->items[pos].doc_number   = (char*)doc;
    top->items[pos].total = total;
}

void create_top10array_for_week(gpointer key, gpointer value, gpointer user_data) {
    char *doc       = key;
    float *totalptr = value;
    Top10Week *top  = user_data;

    insert_top10(top, doc, *totalptr);
}

typedef struct q4weeksInTop10{
	GHashTable* weeksInTop10;
} Q4WeeksTop10;

void process_week (gpointer key, gpointer value, gpointer user_data){

    GHashTable* perPassenger = value;          // doc_number -> float* total_na_semana
    Q4WeeksTop10* q4weekstop10 = user_data;

    if (!perPassenger || !q4weekstop10 || !q4weekstop10->weeksInTop10)
        return;

  	Top10Week top10;
    top10.size = 0; //  inicializar

    // monta o top 10 desta semana
    g_hash_table_foreach(perPassenger, create_top10array_for_week, &top10);

    // contar quantos estiveram no top 10 desta semana
    for (int i = 0; i < top10.size; i++) {
        char* doc_number = top10.items[i].doc_number;

        int *count = g_hash_table_lookup(q4weekstop10->weeksInTop10, doc_number);
        if (!count) {
            count  = g_new(int, 1);
            *count = 1;

            g_hash_table_insert(
                q4weekstop10->weeksInTop10,
                g_strdup(doc_number),
                count
            );
        } else {
            (*count)++;
        }
    }
}

void query4 (FlightManager* flight_manager, ReservationManager* reservation_manager, PassengerManager* passenger_manager, Datetime* filter_d1, Datetime* filter_d2, Passenger* passenger_result){
	if (!flight_manager || !reservation_manager || !passenger_manager) return;

	GHashTable* totalPerWeek = buid_total_per_week(flight_manager, reservation_manager);
	if (!totalPerWeek) return;

	GHashTable* weeksInTop10 = g_hash_table_new_full(
    	g_str_hash,
    	g_str_equal,
    	g_free,
    	g_free
	);

	Q4WeeksTop10 q4weekstop10;
	q4weekstop10.weeksInTop10 = weeksInTop10;

	// para cada semana, processa o top10 e atualiza weeksInTop10
	g_hash_table_foreach(totalPerWeek, process_week, &q4weekstop10);

	char* best_passenger = NULL;
	int max = -1;

	GHashTableIter iter;
	gpointer key, value;
	g_hash_table_iter_init(&iter, weeksInTop10);

	while(g_hash_table_iter_next(&iter, &key, &value)) {
		char* doc = (char*)key;
		int weeks = *(int*)value;

		if(weeks > max || (weeks == max && strcmp(doc, best_passenger)<0)){
			max = weeks;
			best_passenger = doc;
		}
	}

	Passenger* passenger = get_passenger_by_id(passenger_manager, best_passenger);
	passenger_result = passenger;

} */