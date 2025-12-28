#include "../../include/queries/queries_utils.h"

//why is the string length 300
void execute_command(Database* db, const char* input_path){
    int i, len;
    char* result_filename;
    char n_query, separator;

    FILE* input_file = open_file(input_path, "r");

    char line[300];
    char* tokens[300];

    char* result;
	for(i=1; (result = fgets(line, 300, input_file)) != NULL; i++){
    	if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
    	int count = parse_command(line, tokens, 300);
        result_filename = create_results_file_path("resultados/", i);
        FILE* result_file = open_file(result_filename, "w");

        if (((len = strlen(tokens[0])) >= 1)){
            n_query = tokens[0][0];

            if (len == 1) separator = ';';
            else if (len != 1 && tokens[0][len-1] == 'S') separator = '=';
            else separator = '\0';

            if (separator){
                switch (n_query){
                    case '1':
                        execute_query1(db, tokens, result_filename, count, separator);
                        break;
                    case '2':
                        execute_query2(db, tokens, result_filename, count, separator);
                        break;
                    case '3':
                        execute_query3(db, tokens, result_filename, count, separator);
                        break;
                    case '6':
                        execute_query6(db, tokens, result_filename, count, separator);
                        break;
                }
            }
        }
        free(result_filename);
        fclose(result_file);
	}
    fclose(input_file);
}

void execute_query1(Database* db, char** tokens, char* result_path, int count, char separator){
    if (count == 2){
        AirportManager* airport_manager = get_airport_manager(db);
        ReservationManager* reservation_manager = get_reservation_manager(db);
        FlightManager* flight_manager = get_flight_manager(db);

        Airport** result_airport = malloc(sizeof(Airport*));
        *result_airport = NULL;
		int* arrivals = malloc(sizeof(int));
        int* departures = malloc(sizeof(int));

        query1(airport_manager, reservation_manager, flight_manager, tokens[1], result_airport, arrivals, departures);

        char* result = format_output_query1(result_airport, arrivals, departures, separator);
		write_to_result_file(result, result_path);

		free(result);
		free(arrivals);
        free(departures);
		free(result_airport);
    }
}

void execute_query2(Database* db, char** tokens, char* result_path, int count, char separator){
    AircraftManager* aircraft_manager = get_aircraft_manager(db);
    FlightManager* flight_manager = get_flight_manager(db);
    int* len = malloc(sizeof(int));
    Aircraft*** result_aircrafts = malloc(sizeof(Aircraft**));
    int** result_flight_counts = malloc(sizeof(int*));

    char* manufacturer = NULL;
	if (count == 2) manufacturer = NULL;
	else if (count == 3) manufacturer = tokens[2];
	else return;

	query2(aircraft_manager, flight_manager, atoi(tokens[1]), manufacturer, len, result_aircrafts, result_flight_counts);
	char* result = format_output_query2(len, result_aircrafts, result_flight_counts, separator);
	write_to_result_file(result, result_path);

	free(len);
	free(result);
	free(result_aircrafts);
	free(result_flight_counts);
}

void execute_query3(Database* db, char** tokens, char* result_path, int count, char separator){
    if (count == 3){
	    Datetime* d1 = create_datetime(tokens[1], DATE);
		Datetime* d2 = create_datetime(tokens[2], DATE);
		AirportManager* airport_manager = get_airport_manager(db);
		FlightManager* flight_manager = get_flight_manager(db);

		Airport** result_airport = malloc(sizeof(Airport*));
        *result_airport = NULL;
		int* result_count = malloc(sizeof(int));

		query3(d1, d2, flight_manager, airport_manager, result_airport, result_count);
		char* result = format_output_query3(result_airport, result_count, separator);
		write_to_result_file(result, result_path);

		free(result);
		free(result_count);
		free(result_airport);
		destroy_datetime(d1);
		destroy_datetime(d2);
	}
}

void execute_query6(Database* db, char** tokens, char* result_path, int count, char separator){
    ReservationManager* reservation_manager = get_reservation_manager(db);
    FlightManager* flight_manager = get_flight_manager(db);
    PassengerManager* passenger_manager = get_passenger_manager(db);

    int pos = 0;
    char* nationality = malloc(sizeof(char)*100);
    nationality[0] = '\0';
    for(int i=1;i<count;i++){
        pos += snprintf(nationality + pos, 100 - pos, "%s ", tokens[i]);
    }
    if (pos > 0) {
    nationality[pos - 1] = '\0';
    }

    char* result_code = NULL;
    int result_arrival_count = 0;

	query6(flight_manager, passenger_manager, reservation_manager, nationality, &result_code, &result_arrival_count);
    if (result_code != NULL){
        char* result = format_output_query6(result_code, &result_arrival_count, separator);
	    write_to_result_file(result, result_path);
        free(result);
    }

    free(nationality);
	free(result_code);
}
