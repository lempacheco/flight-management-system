#include "../../include/queries/queries_utils.h"

char* create_filename_results(char* results_path, int command_number) {
    char* filename = malloc(255); //255 bytes is the most a filename can have in most file systems

	if (!filename) return NULL;
    sprintf(filename, "%s/command%d_output.txt", results_path, command_number);
    return filename;
}

int parse_command(char* line, char* tokens[], int num_tokens){
	int token_count = 0;
	char* token = string_separator(&line, " ");

	while(token!=NULL && token_count < num_tokens){
		tokens[token_count] = token;
		token_count++;

		token = string_separator(&line, " ");
	}

	return token_count;
}

void execute_command(Database* db, const char* filename){
    int n_commands_executed = 0;
    char* result_filename;
    FILE* file = fopen(filename, "r");
	 if (!file) {
        perror("fopen");
        return;
    }
    int isQ1=0, isQ2=0, isQ3=0;

    char line[300];
    char* tokens[300];

    char* result;
	while((result = fgets(line, 300, file)) != NULL){
    	if (result[strlen(result) - 1] == '\n') result[strlen(result) - 1] = '\0';
    	int count = parse_command(line, tokens, 300);

    	if (count >= 1) {
			if (strcmp(tokens[0], "1") == 0) {
			    if(!isQ1){
					isQ1++;
					printf("\nQuery 1...");
					fflush(stdout);
				}
				if (count == 2){
					AirportManager* airport_manager = get_airport_manager(db);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					query1(airport_manager, tokens[1], result_filename);
					free(result_filename);
				}
    		}
			if (strcmp(tokens[0], "2") == 0) {
                if(!isQ2){
               	isQ2++;
               	printf("Completed\nQuery 2...");
                fflush(stdout);
                }
				if (count == 2){
				    AircraftManager* aircraft_manager = get_aircraft_manager(db);
					FlightManager* flight_manager = get_flight_manager(db);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					query2(aircraft_manager, flight_manager, atoi(tokens[1]), NULL, result_filename);
					free(result_filename);
				}
				if (count ==3){
					AircraftManager* aircraft_manager = get_aircraft_manager(db);
					FlightManager* flight_manager = get_flight_manager(db);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					query2(aircraft_manager, flight_manager, atoi(tokens[1]), tokens[2], result_filename);
					free(result_filename);
				}
    		}
			if (strcmp(tokens[0], "3") == 0) {
                if(!isQ3){
                   	isQ3++;
                   	printf("Completed\nQuery 3...");
                    fflush(stdout);
                }
				if (count == 3){
				    Datetime* d1 = create_datetime(tokens[1], DATE);
					Datetime* d2 = create_datetime(tokens[2], DATE);
					AirportManager* airport_manager = get_airport_manager(db);
					FlightManager* flight_manager = get_flight_manager(db);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					query3(d1, d2, flight_manager, airport_manager, result_filename);
					destroy_datetime(d1);
					destroy_datetime(d2);
					free(result_filename);
				}
    		}
		}
	}

    fclose(file);
	printf("Completed\n");
}
