#include "../../include/loader/loader.h"

typedef void* (*get_manager_function)(Database*);
typedef void* (*create_model_function)(char**, int, Database*);
typedef void (*add_model_function)(void*, void*);

typedef struct modelInfo{
    const char* dataset_filename;
    const char* errors_filename;
    int n_tokens;
    get_manager_function get_manager;
    create_model_function create_model;
    add_model_function add_model;
}ModelInfo;

const ModelInfo model_info[] = {
    { "/aircrafts.csv",    "/aircrafts_errors.csv",    6,  (void*)get_aircraft_manager,     (void*)create_aircraft,    (void*)add_aircraft },
    { "/airports.csv",     "/airports_errors.csv",     8,  (void*)get_airport_manager,      (void*)create_airport,     (void*)add_airport },
    { "/flights.csv",      "/flights_errors.csv",      12, (void*)get_flight_manager,       (void*)create_flight,      (void*)add_flight },
    { "/passengers.csv",   "/passengers_errors.csv",   10, (void*)get_passenger_manager,    (void*)create_passenger,   (void*)add_passenger },
    { "/reservations.csv", "/reservations_errors.csv", 8,  (void*)get_reservation_manager,  (void*)create_reservation, (void*)add_reservation }
};

void loader(Database* db, const char* path){
    int i;
    for (i=0; i<5; i++){
        parse_model(path,
                    RESULTS_DIR,
                    model_info[i].dataset_filename,
                    model_info[i].errors_filename,
                    MAX_LINE_SIZE,
                    model_info[i].n_tokens,
                    model_info[i].get_manager,
                    model_info[i].create_model,
                    model_info[i].add_model,
                    db);
    }
}
