#include "../../include/loader/flight_loader.h"

// len -> max_tokens
void construct_flight(char **attributes, FlightManager* flight_manager, FILE* errors_file, int size_attributes, AircraftManager* aircraft_manager) {
    // if the line contains an error
    int valid = validate_flight_syntactic(attributes, size_attributes);

    if (!valid) {

        write_to_error_file(errors_file, attributes, size_attributes);
        return;
    }

    FlightStatus status;
    if (!strcmp(attributes[6], "On Time")) status=ON_TIME;
    else if (!strcmp(attributes[6], "Delayed")) status=DELAYED;
    else status=CANCELLED;

    Datetime* actual_departure;
    Datetime* actual_arrival;
    if (status == CANCELLED){
        actual_arrival = NULL;
        actual_departure = NULL;
    }else{
        actual_departure = create_datetime(attributes[2], DATETIME);
        actual_arrival = create_datetime(attributes[4], DATETIME);
    }

    int gate = atoi(attributes[5]);
    Datetime* departure = create_datetime(attributes[1], DATETIME);
    Datetime* arrival = create_datetime(attributes[3], DATETIME);

    Flight* flight = create_flight(attributes[0],
                                    departure,
                                    actual_departure,
                                    arrival,
                                    actual_arrival,
                                    gate,
                                    status,
                                    attributes[7],
                                    attributes[8],
                                    attributes[9],
                                    attributes[10],
                                    attributes[11]
                                    );
    if (!flight){
        printf("ERROR: unallocated memory");
        return;
    }

    if (!validate_flight_logic(flight, aircraft_manager)){
        destroy_flight(flight);
        write_to_error_file(errors_file, attributes, size_attributes);
        return;
    }

  	add_flight(flight_manager, flight);
}
