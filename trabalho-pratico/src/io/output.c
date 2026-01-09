#include "../../include/io/output.h"

#include <stdlib.h>
#include <stdio.h>

char* format_output_query1(Airport** airport, int* arrivals, int* departures, char separator){
    char* result = malloc(sizeof(char)*4096);
    if (!airport || !(*airport) || !arrivals ||  !departures){
        snprintf(result, 4096, "%s", "\n");
        return result;
    }

    char type[15];
    switch (get_airport_type(*airport)){
        case 0:
            snprintf(type, 15, "%s", "small_airport");
            break;
        case 1:
            snprintf(type, 15, "%s", "medium_airport");
            break;
        case 2:
            snprintf(type, 15, "%s", "large_airport");
            break;
        case 3:
            snprintf(type, 15, "%s", "heliport");
            break;
        case 4:
            snprintf(type, 15, "%s", "seaplane_base");
            break;

    }

    snprintf(result, 4096, "%s%c%s%c%s%c%s%c%s%c%d%c%d\n", get_airport_code(*airport),
                                                  separator,
                                                  get_airport_name(*airport),
                                                  separator,
                                                  get_airport_city(*airport),
                                                  separator,
                                                  get_airport_country(*airport),
                                                  separator,
                                                  type,
                                                  separator,
                                                  *arrivals,
                                                  separator,
                                                  *departures
                                                );
    return result;
}

char* format_output_query2(int* len, Aircraft*** result_aircrafts, int** result_flight_counts, char separator){
    int i, n_chars_written_last = 0, n_chars_written_total = 0, all_newlines=1;

    char* result = malloc(sizeof(char)*16384);
    if (!len || !result_aircrafts || !result_flight_counts ||  *len <= 0 || !(*result_aircrafts) || !(*result_flight_counts)){
        snprintf(result, 16384, "%s", "\n");
        return result;
    }

    for (i=0;i<(*len);i++){
        if (!((*result_aircrafts)[i])){
            n_chars_written_last = snprintf(result+n_chars_written_total, 16384-n_chars_written_total, "\n");
            n_chars_written_total += n_chars_written_last;
        }else{
            all_newlines = 0;
            const char* identifier = get_aircraft_identifier((*result_aircrafts)[i]);
            const char* manufacturer = get_aircraft_manufacturer((*result_aircrafts)[i]);
            const char* model = get_aircraft_model((*result_aircrafts)[i]);
            const int flight_count = (*result_flight_counts)[i];

            n_chars_written_last = snprintf(result+n_chars_written_total, 16384-n_chars_written_total, "%s%c%s%c%s%c%d\n", identifier,
                                                      separator,
                                                      manufacturer,
                                                      separator,
                                                      model,
                                                      separator,
                                                      flight_count);
            n_chars_written_total += n_chars_written_last;
        }
    }

    if (all_newlines){
        snprintf(result, 16384, "\n");
    }
    return result;
}

char* format_output_query3(Airport** airport, int* count, char separator){
    char* result = malloc(sizeof(char)*4096);
    if (!airport || !(*airport) || !count){
        snprintf(result, 4096, "%s", "\n");
        return result;
    }

    snprintf(result, 4096, "%s%c%s%c%s%c%s%c%d\n", get_airport_code(*airport),
                                                  separator,
                                                  get_airport_name(*airport),
                                                  separator,
                                                  get_airport_city(*airport),
                                                  separator,
                                                  get_airport_country(*airport),
                                                  separator,
                                                  *count);
    return result;
}

char* format_output_query4 (Passenger** passenger, int* count_top_10, char separator){
    char* result = malloc(sizeof(char)*4096);
    if(!passenger || !(*passenger) || !count_top_10){
        snprintf(result, 4096, "%s", "\n");
        return result;
    }

    snprintf(result, 4096, "%s%c%s%c%s%c%s%c%s%c%d\n", get_passenger_doc_number(*passenger),
                                                        separator,
                                                        get_passenger_first_name(*passenger),
                                                        separator,
                                                        get_passenger_last_name(*passenger),
                                                        separator,
                                                        get_passenger_dob(*passenger),
                                                        separator,
                                                        get_passenger_nationality(*passenger),
                                                        separator,
                                                        *count_top_10);

    return result;
}

char* format_output_query5(char** result_airlines, int* result_delays_count, float* result_avg_delays, int n, int len, char separator){
    int i, n_chars_written_last = 0, n_chars_written_total = 0, all_newlines=1;

    char* result = malloc(sizeof(char)*16384);
    if (!result_airlines || !result_avg_delays){
        snprintf(result, 16384, "%s", "\n");
        return result;
    }

    for (i=0;i<n && i<len;i++){
        all_newlines = 0;
        n_chars_written_last = snprintf(result+n_chars_written_total, 16384-n_chars_written_total, "%s%c%d%c%.3f\n",
                                                    result_airlines[i],
                                                    separator,
                                                    result_delays_count[i],
                                                    separator,
                                                    result_avg_delays[i]
                                                    );
        n_chars_written_total += n_chars_written_last;
    }

    if (all_newlines){
        snprintf(result, 16384, "\n");
    }
    return result;
}

char* format_output_query6(char* code, int* arrival_count, char separator){
    char* result = malloc(sizeof(char)*4096);
    if (!code || !arrival_count){
        snprintf(result, 4096, "%s", "\n");
        return result;
    }

    snprintf(result, 4096, "%s%c%d\n",   code,
                                        separator,
                                        *arrival_count
                                                );
    return result;
}

void write_to_result_file(char* result, const char* result_path){
    FILE* result_file = fopen(result_path, "w");

    if (!result_file || !result){
        fprintf(result_file, "\n");
        fclose(result_file);
        return;
    }

    fprintf(result_file, "%s", result);
    fclose(result_file);
}
