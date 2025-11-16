#include "../../include/queries/query3.h"

typedef struct q3Data{
    GHashTable* origins_count;
    Datetime* initial_date;
    Datetime* final_date;
}Q3Data;

typedef struct maxData{
    char* most_frequent;
    int max_count;
} MaxData;

void query3(Datetime* initial_date, Datetime* final_date, FlightManager* flight_manager, AirportManager* airport_manager, const char* results_path){
    Q3Data* q3_data = malloc(sizeof(struct q3Data));
    q3_data->origins_count = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, NULL);
    q3_data->initial_date = initial_date;
    q3_data->final_date = final_date;
    MaxData* max_data = malloc(sizeof(struct maxData));
    max_data->max_count = -1;
    max_data->most_frequent = NULL;

    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);
    GHashTable* airport_ht = get_all_airports_by_id(airport_manager);

    g_hash_table_foreach(flight_ht, (GHFunc)count_origins, q3_data);

    if (!g_hash_table_size(q3_data->origins_count)){
        print_query3(NULL, 0, results_path);
        g_hash_table_destroy(q3_data->origins_count);
        free(q3_data);
        free(max_data);
        return;
    }

    char* origin = find_most_common_origin(q3_data->origins_count, max_data);

    Airport* result = g_hash_table_lookup(airport_ht, origin);

    print_query3(result, max_data->max_count, results_path);

    if (q3_data->origins_count) g_hash_table_destroy(q3_data->origins_count);
    if (q3_data) free(q3_data);
    if (max_data) free(max_data);
    free(origin);
}

void count_origins(__attribute__ ((unused)) gpointer key, gpointer value, gpointer user_data){
    Q3Data* data = user_data;
    Flight* flight = value;
    Datetime* departure = get_flight_actual_departure(flight);

    int valid1 = datetime_cmp(data->initial_date, departure);
    int valid2 = datetime_cmp(data->final_date, departure);
    if (valid1 == 1 || valid1 == -1 || valid2 == 2 || valid2 == -1) return;

    char* origin = get_flight_origin(flight);
    gpointer current = g_hash_table_lookup(data->origins_count, origin);
    int count;
    if (current) count = GPOINTER_TO_INT(current);
    else count = 0;

    g_hash_table_insert(data->origins_count, strdup(origin), GINT_TO_POINTER(count + 1));
}

char* find_most_common_origin(GHashTable* origins_count, MaxData* max_data){
    g_hash_table_foreach(origins_count, (GHFunc)max_count, max_data);

    if (max_data->most_frequent == NULL) return NULL;

    char* result = malloc(5 * sizeof(char));
    strncpy(result, max_data->most_frequent, 4);
    result[4] = '\0';

    return result;
}

void max_count(gpointer key, gpointer value, gpointer user_data){
    MaxData* max_data = user_data;
    int count = GPOINTER_TO_INT(value);

    if (max_data->most_frequent == NULL || count > max_data->max_count){
        max_data->max_count = count;
        max_data->most_frequent = key;
    }else if (count == max_data->max_count){
        if (strcmp(max_data->most_frequent, key) > 0){
            max_data->most_frequent = key;
        }
    }
}

void print_query3(Airport* result, int count, const char* result_path){
    FILE* file = fopen(result_path, "w");

    if (!result){
        fprintf(file, "\n");
        fclose(file);
        return;
    }

    const char* code = get_airport_code(result);
    const char* name = get_airport_name(result);
    const char* city = get_airport_city(result);
    const char* country = get_airport_country(result);

    fprintf(file, "%s,%s,%s,%s,%d\n", code, name, city, country, count);

    fclose(file);
}
