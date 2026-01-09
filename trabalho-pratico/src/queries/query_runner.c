#include "../../include/queries/query_runner.h"

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../../include/io/profiler.h"
#include "../../include/io/parser.h"
#include "../../include/io/file.h"
#include "../../include/io/output.h"
#include "../../include/queries/query1.h"
#include "../../include/queries/query2.h"
#include "../../include/queries/query3.h"
#include "../../include/queries/query4.h"
#include "../../include/queries/query5.h"
#include "../../include/queries/query6.h"

void execute_command(Database *db, const char *input_path)
{
    int i, len;
    char *result_filename;
    char n_query, separator;

    FILE *input_file = open_file(input_path, "r");

    char line[4096];
    char *tokens[4096];

    char *result;
    for (i = 1; (result = fgets(line, 4096, input_file)) != NULL; i++)
    {
        if (result[strlen(result) - 1] == '\n')
            result[strlen(result) - 1] = '\0';

        int count = parse_command(line, tokens, 4096);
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
                        PROFILE_START(Q1)
                        execute_query1(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q1)
                        break;
                
                    case '2':
                        PROFILE_START(Q2)
                        execute_query2(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q2)
                        break;
                
                    case '3':
                        PROFILE_START(Q3)
                        execute_query3(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q3)
                        break;
                
                    case '4':
                        PROFILE_START(Q4)
                        execute_query4(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q4)
                        break;
                
                    case '5':
                        PROFILE_START(Q5)
                        execute_query5(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q5)
                        break;
                
                    case '6':
                        PROFILE_START(Q6)
                        execute_query6(db, tokens, result_filename, count, separator);
                        PROFILE_END(Q6)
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

    fclose(input_file);
}

void execute_query1(Database *db, char **tokens, char *result_path, int count, char separator)
{
    if (count == 2)
    {
        AirportManager *airport_manager = get_airport_manager(db);

        Airport **result_airport = malloc(sizeof(Airport *));
        *result_airport = NULL;
        int *arrivals = malloc(sizeof(int));
        int *departures = malloc(sizeof(int));

        query1(airport_manager, tokens[1], result_airport, arrivals, departures);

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
        AirportManager *airport_manager = get_airport_manager(db);
        FlightManager *flight_manager = get_flight_manager(db);

        Airport **result_airport = malloc(sizeof(Airport *));
        *result_airport = NULL;
        int *result_count = malloc(sizeof(int));

        query3(tokens[1], tokens[2], flight_manager, airport_manager, result_airport, result_count);
        char *result = format_output_query3(result_airport, result_count, separator);
        write_to_result_file(result, result_path);

        free(result);
        free(result_count);
        free(result_airport);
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
        query4(reservation_manager, passenger_manager, tokens[1], tokens[2], result_passenger, count_top_10);

    }

    char *result = format_output_query4(result_passenger, count_top_10, separator);
    write_to_result_file(result, result_path);

    free(result);
    free(count_top_10);
    free(result_passenger);
}

void execute_query5(Database* db, char** tokens, char* result_path, int count, char separator){
    if (count == 2){
        int i;
        FlightManager *flight_manager = get_flight_manager(db);
        char** result_airlines;
        int* result_delay_count;
        float* result_avg_delays;
        int n = atoi(tokens[1]);
        int len = 0;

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
        result = format_output_query6(result_code, &result_arrival_count, separator);
    }
    write_to_result_file(result, result_path);

    free(result);
    free(nationality);
    free(result_code);
}
