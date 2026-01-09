#include "../../include/loader/loader.h"

#include "../../include/io/parser.h"

#include "../../include/io/file.h"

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

int loader(Database* db, const char* path){
    int i;
    const char* dataset_names[5];
    for (i=0; i<5; i++){
        dataset_names[i] = model_info[i].dataset_filename;
    }
    if (!validate_dataset_path(path, dataset_names)){
        fprintf(stderr, "Invalid dataset folder\n");
        return 0;
    }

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

    return 1;
}
