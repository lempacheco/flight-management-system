#include "../../include/queries/queries_utils.h"

// why is the string length 300
void execute_command(Database *db, const char *input_path)
{
    int i, len;
    char *result_filename;
    char n_query, separator;
    int current_query = 0;
    struct timespec start1, end1, start2, end2, start3, end3, start4, end4, start5, end5, start6, end6;
    double elapsed1, elapsed2, elapsed3, elapsed4, elapsed5, elapsed6;

    FILE *input_file = open_file(input_path, "r");

    char line[300];
    char *tokens[300];

    char *result;
    for (i = 1; (result = fgets(line, 300, input_file)) != NULL; i++)
    {
        if (result[strlen(result) - 1] == '\n')
            result[strlen(result) - 1] = '\0';

        int count = parse_command(line, tokens, 300);
        result_filename = create_results_file_path("resultados/", i);

        FILE *result_file = open_file(result_filename, "w");

        if (((len = strlen(tokens[0])) >= 1))
        {
            n_query = tokens[0][0];

            if (len == 1)
                separator = ';';
            else if (len != 1 && tokens[0][len - 1] == 'S')
                separator = '=';
            else
                separator = '\0';

            if (separator)
            {
                switch (n_query)
                {
                case '1':
                    if (current_query == 0){ clock_gettime(CLOCK_REALTIME, &start1); current_query++;}
                    execute_query1(db, tokens, result_filename, count, separator);
                    break;
                case '2':
                    if (current_query == 1){
                        clock_gettime(CLOCK_REALTIME, &end1);
                        elapsed1 = (end1.tv_sec - start1.tv_sec) + (float)(end1.tv_nsec - start1.tv_nsec) / 1000000000;
                        printf("Q1 elapsed time: %.6f seconds\n", elapsed1);
                        clock_gettime(CLOCK_REALTIME, &start2);
                        current_query++;
                    }
                    execute_query2(db, tokens, result_filename, count, separator);
                    break;
                case '3':
                    if (current_query == 2){
                        clock_gettime(CLOCK_REALTIME, &end2);
                        elapsed2 = (end2.tv_sec - start2.tv_sec) + (float)(end2.tv_nsec - start2.tv_nsec) / 1000000000;
                        printf("Q2 elapsed time: %.6f seconds\n", elapsed2);
                        clock_gettime(CLOCK_REALTIME, &start3);
                        current_query++;
                    }
                    execute_query3(db, tokens, result_filename, count, separator);
                    break;
                case '4':
                    if (current_query == 3){
                        clock_gettime(CLOCK_REALTIME, &end3);
                        elapsed3 = (end3.tv_sec - start3.tv_sec) + (float)(end3.tv_nsec - start3.tv_nsec) / 1000000000;
                        printf("Q3 elapsed time: %.6f seconds\n", elapsed3);
                        clock_gettime(CLOCK_REALTIME, &start4);
                        current_query++;
                    }
                    execute_query4(db, tokens, result_filename, count, separator);
                    break;
                case '5':
                    if (current_query == 4){
                        clock_gettime(CLOCK_REALTIME, &end4);
                        elapsed4 = (end4.tv_sec - start4.tv_sec) + (float)(end4.tv_nsec - start4.tv_nsec) / 1000000000;
                        printf("Q4 elapsed time: %.6f seconds\n", elapsed4);
                        clock_gettime(CLOCK_REALTIME, &start5);
                        current_query++;
                    }
                    execute_query5(db, tokens, result_filename, count, separator);
                    break;
                case '6':
                    if (current_query == 5){
                        clock_gettime(CLOCK_REALTIME, &end5);
                        elapsed5 = (end5.tv_sec - start5.tv_sec) + (float)(end5.tv_nsec - start5.tv_nsec) / 1000000000;
                        printf("Q5 elapsed time: %.6f seconds\n", elapsed5);
                        clock_gettime(CLOCK_REALTIME, &start6);
                        current_query++;
                    }
                    execute_query6(db, tokens, result_filename, count, separator);
                    break;
                }
            }
        }
        else
        {

            write_to_result_file("\n", result_filename);
        }

        free(result_filename);
        fclose(result_file);
    }
    if (current_query == 6){
        clock_gettime(CLOCK_REALTIME, &end6);
        elapsed6 = (end6.tv_sec - start6.tv_sec) + (float)(end6.tv_nsec - start6.tv_nsec) / 1000000000;
        printf("Q6 elapsed time: %.6f seconds\n", elapsed6);
    }


    fclose(input_file);
}

void execute_query1(Database *db, char **tokens, char *result_path, int count, char separator)
{
    if (count == 2)
    {
        AirportManager *airport_manager = get_airport_manager(db);
        ReservationManager *reservation_manager = get_reservation_manager(db);
        FlightManager *flight_manager = get_flight_manager(db);

        Airport **result_airport = malloc(sizeof(Airport *));
        *result_airport = NULL;
        int *arrivals = malloc(sizeof(int));
        int *departures = malloc(sizeof(int));

        query1(airport_manager, reservation_manager, flight_manager, tokens[1], result_airport, arrivals, departures);

        char *result = format_output_query1(result_airport, arrivals, departures, separator);
        write_to_result_file(result, result_path);

        free(result);
        free(arrivals);
        free(departures);
        free(result_airport);
    }
}

void execute_query2(Database *db, char **tokens, char *result_path, int count, char separator)
{

    AircraftManager *aircraft_manager = get_aircraft_manager(db);
    int len = 0;
    Aircraft **result_aircrafts = NULL;
    int *result_flight_counts = NULL;

    char *manufacturer = NULL;

    if (count >= 3)
    {
        int total_len = 0;
        for (int i = 2; i < count; i++)
            total_len += strlen(tokens[i]) + 1;
        manufacturer = malloc(total_len + 1);
        manufacturer[0] = '\0';
        for (int i = 2; i < count; i++)
        {
            strcat(manufacturer, tokens[i]);
            if (i < count - 1)
                strcat(manufacturer, " ");
        }
    }

    query2(aircraft_manager, atoi(tokens[1]), manufacturer, &len, &result_aircrafts, &result_flight_counts);
    char *result = format_output_query2(&len, &result_aircrafts, &result_flight_counts, separator);
    write_to_result_file(result, result_path);

    free(result_aircrafts);
    free(result_flight_counts);
    free(result);
    free(manufacturer);
}

void execute_query3(Database *db, char **tokens, char *result_path, int count, char separator)
{
    if (count == 3)
    {
        Datetime *d1 = create_datetime(tokens[1], DATE);
        Datetime *d2 = create_datetime(tokens[2], DATE);
        AirportManager *airport_manager = get_airport_manager(db);
        FlightManager *flight_manager = get_flight_manager(db);

        Airport **result_airport = malloc(sizeof(Airport *));
        *result_airport = NULL;
        int *result_count = malloc(sizeof(int));

        query3(d1, d2, flight_manager, airport_manager, result_airport, result_count);
        char *result = format_output_query3(result_airport, result_count, separator);
        write_to_result_file(result, result_path);

        free(result);
        free(result_count);
        free(result_airport);
        destroy_datetime(d1);
        destroy_datetime(d2);
    }
}

void execute_query4(Database *db, char **tokens, char *result_path, int count, char separator)
{
    ReservationManager *reservation_manager = get_reservation_manager(db);
    PassengerManager *passenger_manager = get_passenger_manager(db);

    Passenger **result_passenger = malloc(sizeof(Passenger *));
    *result_passenger = NULL;
    int *count_top_10 = malloc(sizeof(int));

    if (count == 1)
    {
        query4(reservation_manager, passenger_manager, NULL, NULL, result_passenger, count_top_10);
    }
    else if (count == 3)
    {
        Datetime *fd1 = create_datetime(tokens[1], DATE);
        Datetime *fd2 = create_datetime(tokens[2], DATE);
        query4(reservation_manager, passenger_manager, fd1, fd2, result_passenger, count_top_10);

        destroy_datetime(fd1);
        destroy_datetime(fd2);
    }

    char *result = format_output_query4(result_passenger, count_top_10, separator);
    write_to_result_file(result, result_path);

    free(result);
    free(count_top_10);
    free(result_passenger);
}

void execute_query5(Database* db, char** tokens, char* result_path, int count, char separator){
    int i;
    FlightManager *flight_manager = get_flight_manager(db);
    char** result_airlines;
    int* result_delay_count;
    float* result_avg_delays;
    int n = atoi(tokens[1]);
    int len;

    query5(flight_manager, n, &result_airlines, &result_delay_count, &result_avg_delays, &len);

    char* result = format_output_query5(result_airlines, result_delay_count, result_avg_delays, n, len, separator);
    write_to_result_file(result, result_path);

    free(result_avg_delays);
    free(result_delay_count);
    for (i=0; i<n && i<len; i++){
        free(result_airlines[i]);
    }

    free(result_airlines);
    free(result);
}

void execute_query6(Database *db, char **tokens, char *result_path, int count, char separator)
{
    ReservationManager *reservation_manager = get_reservation_manager(db);
    FlightManager *flight_manager = get_flight_manager(db);
    PassengerManager *passenger_manager = get_passenger_manager(db);

    int pos = 0;
    char *nationality = malloc(sizeof(char) * 100);
    nationality[0] = '\0';
    for (int i = 1; i < count; i++)
    {
        pos += snprintf(nationality + pos, 100 - pos, "%s ", tokens[i]);
    }
    if (pos > 0)
    {
        nationality[pos - 1] = '\0';
    }

    char *result_code = NULL;
    int result_arrival_count = 0;

    query6(flight_manager, passenger_manager, reservation_manager,
           nationality, &result_code, &result_arrival_count);

    char *result = NULL;
    if (result_code != NULL)
    {
        // output com dados, format_output_query6 já termina com '\n'
        result = format_output_query6(result_code, &result_arrival_count, separator);
    }
    // mesmo que result seja NULL, write_to_result_file tem de escrever "\n"
    write_to_result_file(result, result_path);

    free(result);
    free(nationality);
    free(result_code);
}
