#include "../../include/queries/query_writer.h"


char* create_filename_results(char* results_path, int command_number) {
    char* filename = malloc(255); //255 bytes is the most a filename can have in most file systems

	if (!filename) return NULL;
    sprintf(filename, "%s/command%d_output.txt", results_path, command_number);
    return filename;
}

void print_query1(const Query1Result *result, const char* result_path){
    FILE* file = fopen(result_path, "w");
    if (!file) return;

    if (result == NULL || result->valid == 0){
        fprintf(file, "\n");
    } else {
        fprintf(file, "%s,%s,%s,%s,%s\n",
                result->code,
                result->name,
                result->city,
                result->country,
                result->type);
    }

    fclose(file);
}

void print_query2(const Query2Result *result, const char *result_path, int n) {
    FILE* file = fopen(result_path, "w");
    if (!file) return;

    if (!result->valid || !result->results) {
        fprintf(file, "\n");
        fclose(file);
        return;
    }

    // garante que não passamos do tamanho do array
    if (n > (int) result->results->len)
        n = (int) result->results->len;

    for (int i = 0; i < n; i++) {
        AircraftList* index = g_array_index(result->results, AircraftList*, i);

        const char* identifier   = get_aircraft_identifier(index->aircraft);
        const char* manufacturer = get_aircraft_manufacturer(index->aircraft);
        const char* model        = get_aircraft_model(index->aircraft);
        int flight_count         = index->flight_count;

        fprintf(file, "%s,%s,%s,%d\n",
                identifier, manufacturer, model, flight_count);
    }

    fclose(file);
}

void print_query3(const Query3Result *result, const char* result_path){
    FILE* file = fopen(result_path, "w");
    if (!file) return;

    if (!result->valid || !result->airport) {
        fprintf(file, "\n");
        fclose(file);
        return;
    }

    const char* code    = get_airport_code(result->airport);
    const char* name    = get_airport_name(result->airport);
    const char* city    = get_airport_city(result->airport);
    const char* country = get_airport_country(result->airport);

    fprintf(file, "%s,%s,%s,%s,%d\n",
            code, name, city, country, result->count);

    fclose(file);
}



/* void print_query3(Airport* result, int count, const char* result_path){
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
 */
/* void write_query2(GArray* results, const char* result_path, int n){
    FILE* file = fopen(result_path, "w");
    int i;

    if (!results){
        fprintf(file, "\n");
        fclose(file);
        return;
    }

    for (i=0;i<n;i++){
        Aircraft_list* index = g_array_index(results, Aircraft_list*, i);

        const char* identifier = get_aircraft_identifier(index->aircraft);
        const char* manufacturer = get_aircraft_manufacturer(index->aircraft);
        const char* model = get_aircraft_model(index->aircraft);
        const int flight_count = index->flight_count;

        fprintf(file, "%s,%s,%s,%d\n", identifier, manufacturer, model, flight_count);
    }

    fclose(file);
} */