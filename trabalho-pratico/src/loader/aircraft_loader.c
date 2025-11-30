#include "../../include/loader/aircraft_loader.h"

void construct_aircraft(char **attributes, AircraftManager* aircraft_manager, FILE* errors_file, int size_attributes) {
    int valid = validate_aircraft(attributes, size_attributes);

    if (!valid){

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    if(!validate_datetime_value(attributes[3], "year")) return;
    Datetime* year = create_datetime(attributes[3], YEAR);

	Aircraft* aircraft = create_aircraft (attributes[0],
                                          attributes[1],
                                          attributes[2],
                                          year,
                                          atoi(attributes[4]),
                                          atoi(attributes[5])
                                         );
    if (!aircraft){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_aircraft(aircraft_manager, aircraft);
}
