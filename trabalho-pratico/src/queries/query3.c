#include "../../include/queries/query3.h"

#include "../../include/models/datetime.h"
#include "../../include/loader/loader.h"

void query3(char initial_date[], char final_date[], FlightManager* flight_manager, AirportManager* airport_manager, __attribute__ ((unused)) Airport** result_airport, int* result_count){
    int initial_date_as_integer = date_to_integer(initial_date);
    int final_date_as_integer = date_to_integer(final_date);

        int airport_count = get_airports_by_int_id_size(airport_manager);

        Airport** airports = get_all_airports_by_int_id(airport_manager);

        int max_airport_id = -1;
        int max_count = 0;

        for (int airport_id = 0; airport_id < airport_count; airport_id++) {
            const DayList* dl = get_departure_days_for_airport(flight_manager, airport_id);

            if (dl && get_departure_days_size(dl) != 0){
                int count = count_departures_in_range(dl, initial_date_as_integer, final_date_as_integer);

                if (count != 0){
                    if (max_airport_id == -1 || count > max_count) {
                        max_airport_id = airport_id;
                        max_count = count;
                    }
                    else if (count == max_count) {
                        const char* curr_code = get_airport_code(airports[airport_id]);
                        const char* best_code = get_airport_code(airports[max_airport_id]);

                        if (strcmp(curr_code, best_code) < 0) max_airport_id = airport_id;
                    }
                }
            }
        }


        if (max_airport_id == -1) {
            *result_airport = NULL;
            *result_count = 0;
            return;
        }

        *result_airport = airports[max_airport_id];
        *result_count = max_count;
}
