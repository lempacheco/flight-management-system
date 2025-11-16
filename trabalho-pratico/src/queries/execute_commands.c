#include "../../include/queries/execute_commands.h"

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

void execute_commands(Database* database, const char* filename){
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
					AirportManager* airport_manager = get_airport_manager(database);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					Query1Result q1_result = query1(airport_manager, tokens[1]);
					print_query1(&q1_result, result_filename);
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
					AircraftManager* aircraft_manager = get_aircraft_manager(database);
					FlightManager* flight_manager = get_flight_manager(database);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					Query2Result q2_result = query2(aircraft_manager, flight_manager, atoi(tokens[1]), tokens[2]);
					print_query2(&q2_result, result_filename, atoi(tokens[1]));
					free(result_filename);
				}
				if (count ==3){
					AircraftManager* aircraft_manager = get_aircraft_ht(database);
					FlightManager* flight_manager = get_flight_ht(database);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					Query2Result q2_result = query2(aircraft_manager, flight_manager, atoi(tokens[1]), tokens[2]);
					print_query2(&q2_result, result_filename, atoi(tokens[1]));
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
					AirportManager* airport_manager = get_airport_manager(database);
					FlightManager* flight_manager = get_flight_manager(database);
					n_commands_executed++;
					result_filename = create_filename_results("resultados/", n_commands_executed);
					Query3Result q3_result = query3(d1, d2, flight_manager, airport_manager);
					print_query3(&q3_result, result_filename);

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
