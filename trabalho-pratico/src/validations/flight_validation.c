#include "../../include/validations/flight_validation.h"

#include <glib.h>
#include "../../include/validations/utils_validation.h"
#include "../../include/validations/datetime_validation.h"
#include "../../include/validations/aircraft_validation.h"
#include "../../include/validations/airport_validation.h"
#include "../../include/validations/utils_validation.h"
#include "../../include/models/datetime.h"

int validate_flight(char **attributes, int size_attributes, AircraftManager* aircraft_manager, int* today){
    return (validate_flight_syntactic(attributes, size_attributes, today) && validate_flight_logic(attributes, aircraft_manager));
}

int validate_flight_syntactic(char **attributes, int size_attributes, int* today) {
    if (validate_parameter_empty(attributes, size_attributes) == 0) return 0;

    return(validate_flight_id(attributes[0]) &&
            validate_flight_datetime_value(attributes[1], attributes[6], 0, today) &&
            validate_flight_datetime_value(attributes[2], attributes[6], 1, today) &&
            validate_flight_datetime_value(attributes[3], attributes[6], 0, today) &&
            validate_flight_datetime_value(attributes[4], attributes[6], 1, today) &&
            validate_flight_status(attributes[6]) &&
            validate_airport_code(attributes[7]) &&
            validate_airport_code(attributes[8]) &&
            validate_aircraft_id(attributes[9])
            );
}

int validate_flight_id(char* id){
    int i, r=1, len=strlen(id);
    if (len != 7 && len != 8) return 0;

    if (id[0] < 'A' || id[0] > 'Z') return 0;
    if (id[1] < 'A' || id[1] > 'Z') return 0;

    for (i=2; i<len-1 && r; i++){
        if (id[i] < '0' || id[i] > '9') r=0;
    }

    return r;
}

int validate_flight_datetime_value(char value [], char* status, int isActual, int* today){
    if (!strcmp(value, "N/A")){
        if (!strcmp(status, "Cancelled") && isActual) return 1;
        else return 0;
    }

    return validate_datetime(value, today);
}

int validate_flight_status(char* status){
    return (!strcmp(status, "Cancelled") || !strcmp(status, "On Time") || !strcmp(status, "Delayed"));
}

int validate_flight_logic(char** attributes, AircraftManager* aircraft_manager){
    char* status = attributes[6];

    char* departure = attributes[1];
    char* actual_departure = attributes[2];
    char* arrival = attributes[3];
    char* actual_arrival = attributes[4];

    char* destination = attributes[8];
    char* origin = attributes[7];

    //destination has to be different than origin
    if (!strcmp(destination, origin)) return 0;

    //if status is CANCELLED, actual departure and actual arrival should be "N/A"
    if (strcmp(status, "Cancelled")==0) {
        if (strcmp(actual_departure, "N/A") != 0) return 0;
        if (strcmp(actual_arrival, "N/A") != 0) return 0;
    }

    //if status is not CANCELLED, actual departure and actual arrival should not be "N/A"
    if (strcmp(status, "Cancelled") != 0) {
        if (strcmp(actual_departure, "N/A") == 0 || strcmp(actual_arrival, "N/A") == 0) {
            return 0;
        }
    }

    //arrival and actual arrival can't be older than departure and actual departure, respectively
    if (datetime_cmp(departure, arrival) >= 0) return 0;
    if ((strcmp(actual_departure, "N/A") != 0) && (strcmp(actual_arrival, "N/A") != 0))
        if (datetime_cmp(actual_departure, actual_arrival) >= 0) return 0;

    //aircraft should be an existing aircraft
    Aircraft* aircraft_exists = g_hash_table_lookup(get_all_aircrafts_by_id(aircraft_manager), attributes[9]);
    if (aircraft_exists == NULL) return 0;

    //if status is delayed actual departure and actual arrival have to be more recent than departure and arrival, respectively
    if (strcmp(status, "Delayed")==0){
        if (actual_departure && actual_arrival){
            if (datetime_cmp(actual_departure, departure) <= 0) return 0;
            if (datetime_cmp(actual_arrival, arrival) <= 0) return 0;
        }else return 0;//actual_departure and actual_arrival shouldnt be NULL with DELAYED status
    }

    return 1;
}
