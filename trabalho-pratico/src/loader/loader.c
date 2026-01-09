#include "../../include/loader/loader.h"

#include "../../include/io/parser.h"

#define RESULTS_DIR "resultados"
#define MAX_LINE_SIZE 16384

typedef struct modelInfo{
    const char* dataset_filename;
    const char* errors_filename;
    int n_tokens;
    ModelType model_type;
}ModelInfo;

const ModelInfo model_info[] = {
    { "/aircrafts.csv",    "/aircrafts_errors.csv",    6,  AIRCRAFT },
    { "/airports.csv",     "/airports_errors.csv",     8,  AIRPORT },
    { "/flights.csv",      "/flights_errors.csv",      12, FLIGHT },
    { "/passengers.csv",   "/passengers_errors.csv",   10, PASSENGER },
    { "/reservations.csv", "/reservations_errors.csv", 8,  RESERVATION }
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
                    model_info[i].model_type,
                    db);
    }
}
