#include "../../include/validations/flight_validation.h"

int validate_flight(char **attributes, int size_attributes, AircraftManager* aircraft_manager){
    return (validate_flight_syntactic(attributes, size_attributes) && validate_flight_logic(attributes, size_attributes, aircraft_manager));
}

int validate_flight_syntactic(char **attributes, int size_attributes) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return(validate_flight_id(attributes[0]) &&
            validate_flight_datetime_value(attributes[1], attributes[6], 0) &&
            validate_flight_datetime_value(attributes[2], attributes[6], 1) &&
            validate_flight_datetime_value(attributes[3], attributes[6], 0) &&
            validate_flight_datetime_value(attributes[4], attributes[6], 1) &&
            validate_flight_gate(attributes[5]) &&
            validate_flight_status(attributes[6]) &&
            validate_airport_code(attributes[7]) &&
            validate_airport_code(attributes[8]) &&
            validate_aircraft_id(attributes[9])
            );
}

int validate_flight_id(char* id){
    int i, r=1;
    if (strlen(id) != 7) return 0;

    if (id[0] < 'A' || id[0] > 'Z') return 0;
    if (id[1] < 'A' || id[1] > 'Z') return 0;

    for (i=2; i<6 && r; i++){
        if (id[i] < '0' || id[i] > '9') r=0;
    }

    return r;
}

int validate_flight_datetime_value(char* value, char* status, int isActual){
    if (!strcmp(value, "N/A")){
        if (!strcmp(status, "Cancelled") && isActual) return 1;
        else return 0;
    }

    return validate_datetime_value(value, DATETIME);
}

int validate_flight_gate(char* gate){
    int len = strlen(gate), r=1, i;
    for(i=0; i<len && r; i++){
        if (gate[i] < '0' || gate[i] > '9') r=0;
    }
    return r;
}

int validate_flight_status(char* status){
    return (!strcmp(status, "Cancelled") || !strcmp(status, "On Time") || !strcmp(status, "Delayed"));
}

int validate_flight_logic(char** attributes, int size_attributes, AircraftManager* aircraft_manager){
    fflush(stdout);
    FlightStatus status = get_flight_status(flight);

    Datetime* departure = get_flight_departure(flight);
    Datetime* actual_departure = get_flight_actual_departure(flight);
    Datetime* arrival = get_flight_arrival(flight);
    Datetime* actual_arrival = get_flight_actual_arrival(flight);

    char* destination = get_flight_destination(flight);
    char* origin = get_flight_origin(flight);

    //destination has to be different than origin
    if (!strcmp(destination, origin)) return 0;

    //if status is CANCELLED, actual departure and actual arrival should be "N/A"
    if (status == CANCELLED) {
        if (actual_departure != NULL) return 0;
        if (actual_arrival   != NULL) return 0;
    }

    //arrival and actual arrival can't be older than departure and actual departure, respectively
    if (datetime_cmp(departure, arrival) != 2) return 0;
    if (actual_departure && actual_arrival)
        if (datetime_cmp(actual_departure, actual_arrival) != 2) return 0;

    //aircraft should be an existing aircraft
    Aircraft* aircraft_exists = g_hash_table_lookup(get_all_aircrafts_by_id(aircraft_manager), get_flight_aircraft(flight));
    if (aircraft_exists == NULL) return 0;

    //if status is delayed actual departure and actual arrival have to be more recent than departure and arrival, respectively
    if (status == DELAYED){
        if (actual_departure && actual_arrival){
            if (datetime_cmp(actual_departure, departure) != 1) return 0;
            if (datetime_cmp(actual_arrival, arrival) != 1) return 0;
        }else return 0;//actual_departure and actual_arrival shouldnt be NULL with DELAYED status
    }

    return 1;
}
