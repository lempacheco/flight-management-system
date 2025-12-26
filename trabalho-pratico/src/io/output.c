#include "../../include/io/output.h"

char* format_output_query1(Airport** airport, int* arrivals, int* departures, char separator){
    char* result = malloc(sizeof(char)*300);
    if (!airport || !(*airport) || !arrivals ||  !departures){
        snprintf(result, 300, "%s", "\n");
        return result;
    }

    snprintf(result, 300, "%s%c%s%c%s%c%s%c%d%c%d\n", get_airport_code(*airport),
                                                  separator,
                                                  get_airport_name(*airport),
                                                  separator,
                                                  get_airport_city(*airport),
                                                  separator,
                                                  get_airport_country(*airport),
                                                  separator,
                                                  *arrivals,
                                                  separator,
                                                  *departures
                                                );
    return result;
}

char* format_output_query3(Airport** airport, int* count, char separator){
    char* result = malloc(sizeof(char)*300);
    if (!airport || !(*airport) || !count){
        snprintf(result, 300, "%s", "\n");
        return result;
    }

    snprintf(result, 300, "%s%c%s%c%s%c%s%c%d\n", get_airport_code(*airport),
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
