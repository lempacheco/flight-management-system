#include "../../include/queries/query1.h"


typedef struct q1 {
    const char *airport_code;
    GHashTable *reservation_counts;   // flight_id -> *int
    int arrivals;
    int departures;
} Q1;

typedef struct q1Data {
    GHashTable *counts;   // flight_id -> int*
} Q1Data;


void count_reservation_flights(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data) {
    Reservation *reservation = value;
    Q1Data *q1data = user_data;

    if (reservation == NULL) return;
    if (q1data == NULL) return;
    if (q1data->counts == NULL) return;

    char **fids = get_reservation_flight_ids(reservation);

    if (fids != NULL) {
        int i = 0;

        while (fids[i] != NULL) {
            char *fid = fids[i];
            if (fid != NULL) {
                int *count_ptr = (int*) g_hash_table_lookup(q1data->counts, fid);
                if (count_ptr == NULL) {
                    // primeira vez que aparece este flight_id
                    count_ptr = malloc(sizeof(int));
                    if (count_ptr != NULL) {
                        *count_ptr = 1;
                        g_hash_table_insert(
                            q1data->counts,
                            g_strdup(fid),
                            count_ptr
                        );
                    }
                } else {
                    // á existia, incrementa
                    *count_ptr = *count_ptr + 1;
                }
            }
            i++;
        }
    }
}

// Constroi GHashTable *reservation_counts
GHashTable* count_reservation_by_fligth_id(ReservationManager *reservation_manager) {

    GHashTable *counts = g_hash_table_new_full(
        g_str_hash,
        g_str_equal,
        g_free,
        free      // liberta o int* que vamos alocar
    );

    if (reservation_manager == NULL) return counts;

    GHashTable *reservation_ht = get_all_reservations_by_id(reservation_manager);
    if (reservation_ht == NULL) return counts;

    Q1Data q1data;
    q1data.counts = counts;

    // percorre todas as reservas
    g_hash_table_foreach(reservation_ht, count_reservation_flights, &q1data);

    return counts;
}

void q1_process_flight(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data) {

    Flight *f = value;
    Q1 *sq1 = user_data;

    if (sq1 == NULL) return;
    if (sq1->reservation_counts == NULL) return;
    if (f == NULL) return;


    FlightStatus status = get_flight_status(f);
    if (status == 2) return;

    char *origin = get_flight_origin(f);
    char *destination = get_flight_destination(f);


    int m_origin = 0;
    int m_destination = 0;

    if (origin != NULL) {
        if (strcmp(origin, sq1->airport_code) == 0) {
            m_origin = 1;
        }
    }

    if (destination != NULL) {
        if (strcmp(destination, sq1->airport_code) == 0) {
            m_destination = 1;
        }
    }

    if (m_origin == 0 && m_destination == 0) return;

    // pegar id do voo e buscar o nº passageiros na hash
    char *fid = get_flight_id(f);

    int *count_ptr;
    int count;

    if(fid != NULL){
        count_ptr = (int*) g_hash_table_lookup(sq1->reservation_counts, fid);

        if (count_ptr != NULL) {
            count = *count_ptr;
        } else count = 0;

        if (m_origin == 1){
            sq1->departures = sq1->departures + count;
        }

        if (m_destination == 1){
            sq1->arrivals = sq1->arrivals + count;
        }

    }
}


void q1_count_arrivals_departures (ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], int *arrivals, int *departures){

    if (arrivals != NULL)   *arrivals   = 0;
    if (departures != NULL) *departures = 0;

    if (reservation_manager == NULL || flight_manager == NULL) return;

    GHashTable *flight_counts = count_reservation_by_fligth_id(reservation_manager);

    Q1 sq1;
    sq1.airport_code = code;
    sq1.arrivals = 0;
    sq1.departures = 0;
    sq1.reservation_counts = flight_counts;

    // percorre todos os voos com foreach
    GHashTable *flights_ht = get_all_flights_by_id(flight_manager);

    if (flights_ht != NULL) {
        g_hash_table_foreach(flights_ht, q1_process_flight, &sq1);
    }

    if (arrivals != NULL)   *arrivals   = sq1.arrivals;
    if (departures != NULL) *departures = sq1.departures;

    g_hash_table_destroy(flight_counts);
}

// id -> code
void query1(AirportManager* airport_manager, ReservationManager* reservation_manager, FlightManager* flight_manager, char code[], Airport** airport_result, int* arrivals, int* departures){

	if (validate_airport_code(code)==0) return;

    if (airport_manager == NULL || reservation_manager == NULL || flight_manager == NULL) return;

    if (arrivals != NULL)   *arrivals   = 0;
    if (departures != NULL) *departures = 0;
    if (airport_result != NULL) *airport_result = NULL;

	Airport* a = get_airport_by_id(airport_manager, code);
	if (!a) return;


    if (airport_result != NULL) *airport_result = a;

/* 	const char* name = get_airport_name(a);
	const char* city = get_airport_city(a);
	const char* country = get_airport_country(a);
	char* type;
	if (get_airport_type(a) == 0) {
		type = "small_airport";
	} else if (get_airport_type(a) == 1) {
		type = "medium_airport";
	} else if (get_airport_type(a) == 2) {
		type = "large_airport";
	} else if (get_airport_type(a) == 3) {
		type = "heliport";
	} else {
		type = "seaplane_base";
	}
 */
    q1_count_arrivals_departures(reservation_manager, flight_manager, code, arrivals, departures);
}