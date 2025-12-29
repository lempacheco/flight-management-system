#include "../../../include/io/parser/parser.h"

char* trim_quotes_and_newlines(char* line) {
    if (!line) return NULL;

    int len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' ||
                       line[len - 1] == ' '  || line[len - 1] == '\t')) {
        line[--len] = '\0';
    }

    if (len >= 2 && line[0] == '"' && line[len - 1] == '"') {
        line[len - 1] = '\0';
        line++;
    }

    return line;
}

char* string_separator(char** line, const char* separator) {
  if (*line == NULL) {
    return NULL;
  }

  char* start = *line;
  char* end = strstr(start, separator);

  if (end != NULL) {
    *end = '\0';
    *line = end + strlen(separator);
  } else {
    *line = NULL;
  }

  return start;
}

int parse_line(char* line, char* tokens[], int num_tokens) {
  int token_count = 0;

  // remove as aspas da ponta
  line = trim_quotes_and_newlines(line);

  char* token = string_separator(&line, SEPARATOR);

  while (token != NULL && token_count < num_tokens) {
      tokens[token_count] = token;
      token_count++;

      token = string_separator(&line, SEPARATOR);
    }

  return token_count;
}

void parse_model(const char* datasets_directory,
                 const char* results_directory,
                 const char* dataset_filename,
                 const char* errors_filename,
                 int max_line_size,
                 int n_tokens,
                 ModelType model_type,
                 Database* db){
    int len;

    //create filenames and open files
    char* dataset_path = create_file_path(datasets_directory, dataset_filename);
    char* errors_path = create_file_path(results_directory, errors_filename);

    FILE* dataset_file = open_file(dataset_path, "r");
    FILE* errors_file = open_file(errors_path, "w");

    char line[max_line_size];
	  char* tokens[n_tokens];

	  //skip headers of the file
	  char* result = fgets(line, max_line_size, dataset_file);
	  fprintf(errors_file, "%s", result);

	//parse file
	  while ((result = fgets(line, max_line_size, dataset_file))) {
	    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, n_tokens);

		int valid = 0;
		switch (model_type){
		    case AIRCRAFT:
				if ((valid = validate_aircraft(tokens, n_tokens))){
                    Aircraft* new_aircraft = create_aircraft(tokens);
                    add_aircraft(get_aircraft_manager(db), new_aircraft);
				}
				break;
			case AIRPORT:
    			if ((valid = validate_airport(tokens, n_tokens))){
                        Airport* new_airport = create_airport(tokens);
                        add_airport(get_airport_manager(db), new_airport);
    			}
          		break;
            case FLIGHT:
				valid = validate_flight(tokens, n_tokens, get_aircraft_manager(db));
                if (strcmp(tokens[6], "Cancelled") != 0) {
                    if (strcmp(tokens[2], "N/A") == 0 || strcmp(tokens[4], "N/A") == 0) {
                        valid = 0;
                    }
                }
                if (valid){
                    Flight* new_flight = create_flight(tokens);
                    add_flight(get_flight_manager(db), new_flight);

                    // construct q2_flight_count

                    if (get_flight_status(new_flight) != CANCELLED) {
                      const char* flight_aircraft = get_flight_aircraft(new_flight);
                      if(flight_aircraft){
                        Aircraft* a = get_aircraft_by_id(get_aircraft_manager(db), flight_aircraft);
                        if (a){
                          inc_q2_flight_count(a);
                        }
                      }
                    }
				}
				break;
			case PASSENGER:
    			if ((valid = validate_passenger(tokens, n_tokens))){
                        Passenger* new_passenger = create_passenger(tokens);
                        add_passenger(get_passenger_manager(db), new_passenger);
    			}
                break;
            case RESERVATION:
                if ((valid = validate_reservation(tokens, n_tokens, get_passenger_manager(db), get_flight_manager(db)))){
                    Reservation* new_reservation = create_reservation(tokens);
                    add_reservation(get_reservation_manager(db), new_reservation);
     			}
                break;
		}

		if (!valid){
		    write_to_errors_file(errors_file, tokens, n_tokens);
		}
	}

	fclose(errors_file);
	fclose(dataset_file);
	free(dataset_path);
	free(errors_path);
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
