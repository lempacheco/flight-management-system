#include "../../../include/io/parser/parser.h"

int* get_today() {
    time_t t = time(NULL);
    struct tm tm;
    localtime_r(&t, &tm);

    int* today = malloc(sizeof(int)*3);

    today[0] = tm.tm_year + 1900;
    today[1] = tm.tm_mon + 1;
    today[2] =    tm.tm_mday;

    return today;
}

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
    int* today = get_today();

    //create filenames and open files
    char* dataset_path = create_file_path(datasets_directory, dataset_filename);
    char* errors_path = create_file_path(results_directory, errors_filename);

    FILE* dataset_file = open_file(dataset_path, "r");
    FILE* errors_file = open_file(errors_path, "w");

    // I/O mais rápido (importante em datasets grandes)
    setvbuf(dataset_file, NULL, _IOFBF, 16<<20);
    setvbuf(errors_file,  NULL, _IOFBF, 8<<20);

    char line[max_line_size];
	  char* tokens[n_tokens];

	  //skip headers of the file
	  char* result = fgets(line, max_line_size, dataset_file);
	  fprintf(errors_file, "%s", result);

    AircraftManager* aircraft_manager = get_aircraft_manager(db);
    AirportManager* airport_manager = get_airport_manager(db);
    PassengerManager* passenger_manager = get_passenger_manager(db);
    ReservationManager* reservation_manager = get_reservation_manager(db);
    FlightManager* flight_manager = get_flight_manager(db);

	//parse file
	  while ((result = fgets(line, max_line_size, dataset_file))) {
	    len = strlen(result);
		if (len > 0 && (result[len - 1] == '\n' || result[len - 1] == '\r')) result[--len] = '\0';
		parse_line(line, tokens, n_tokens);

		int valid = 0;
		switch (model_type){
		    case AIRCRAFT:
				if ((valid = validate_aircraft(tokens, n_tokens, today))){
                    Aircraft* new_aircraft = create_aircraft(tokens);
                    add_aircraft(aircraft_manager, new_aircraft);
				}
				break;
			case AIRPORT:
    			if ((valid = validate_airport(tokens, n_tokens))){
                        Airport* new_airport = create_airport(tokens);
                        add_airport(airport_manager, new_airport);
    			}
          		break;
            case FLIGHT:
				valid = validate_flight(tokens, n_tokens, get_aircraft_manager(db), today);
                if (strcmp(tokens[6], "Cancelled") != 0) {
                    if (strcmp(tokens[2], "N/A") == 0 || strcmp(tokens[4], "N/A") == 0) {
                        valid = 0;
                    }
                }
                if (valid){
                    Flight* new_flight = create_flight(tokens);
                    add_flight(flight_manager, new_flight);

                    // construct q2_flight_count

                    if (get_flight_status(new_flight) != CANCELLED) {
                      const char* flight_aircraft = get_flight_aircraft(new_flight);
                      if(flight_aircraft){
                        Aircraft* a = get_aircraft_by_id(aircraft_manager, flight_aircraft);
                        if (a){
                          inc_q2_flight_count(a);
                        }
                      }
                    }
				}
				break;
			case PASSENGER:
    			if ((valid = validate_passenger(tokens, n_tokens, today))){
                        Passenger* new_passenger = create_passenger(tokens);
                        add_passenger(passenger_manager, new_passenger);
    			}
                break;
            case RESERVATION:
                if ((valid = validate_reservation(tokens, n_tokens, passenger_manager, flight_manager))){
                    Reservation* new_reservation = create_reservation(tokens);
                    Passenger* p = get_passenger_by_id(passenger_manager, get_reservation_document_number(new_reservation));
                    set_q6_reservation_nationality(new_reservation, get_passenger_nationality(p));
                    add_reservation(reservation_manager, new_reservation);

                    q1_on_reservation_added(airport_manager, flight_manager, new_reservation);

                    char* fid1 = get_reservation_flight_id1(new_reservation);
                    if(fid1[0]) {
                      Flight* flight = get_flight_by_id(flight_manager, fid1);

                      if(flight){
                        char* departure = get_flight_departure(flight);
                        char* week_key = get_week_by_datetime(departure);
                        char* doc = get_reservation_document_number(new_reservation);
                        float price = get_reservation_price(new_reservation);

                        update_week(reservation_manager, doc, price, week_key);

                      }
                    }
     			}
                break;
		}

		if (!valid){
		    write_to_errors_file(errors_file, tokens, n_tokens);
		}
	}
			
	free(today);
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

char* get_week_by_datetime(char departure[]){
  if (departure[0] == '\0') return NULL;

  int year  = get_year(departure);
  int month = get_month(departure);
  int day   = get_day(departure);

  struct tm TM;
  memset(&TM, 0, sizeof(struct tm));

  TM.tm_year = year - 1900;
	TM.tm_mon  = month - 1;
  TM.tm_mday = day;
  TM.tm_hour = 12;

  if (mktime(&TM) == (time_t)-1) {
      return NULL;
  }

  int wday = TM.tm_wday; // 0 = sunday

  TM.tm_mday -= wday;

  if (mktime(&TM) == (time_t)-1) {
    return NULL;
  }

  char *sunday = malloc(20);
  if (!sunday) return NULL;

  snprintf(sunday, 20, "%04d-%02d-%02d",
           TM.tm_year + 1900,
           TM.tm_mon + 1,
           TM.tm_mday);

  return sunday;

}

void update_week(ReservationManager* reservation_manager, const char* doc, float price, char* week_key){
  if (!reservation_manager || !doc || !week_key) return;

  GHashTable* totalPerWeek = get_total_per_week(reservation_manager);
  GHashTable* weekTable = get_week_table(reservation_manager, week_key);

  if(!weekTable){
    weekTable = g_hash_table_new_full(g_str_hash,
                g_str_equal,
                g_free,
                free);
    g_hash_table_insert(totalPerWeek, week_key, weekTable);
  } else free(week_key);

  float* total = g_hash_table_lookup(weekTable, doc);
  if(!total){
    total = malloc(sizeof(float));
    *total = price;
    g_hash_table_insert(weekTable, g_strdup(doc), total);
  } else {
    *total += price;
  }
}
