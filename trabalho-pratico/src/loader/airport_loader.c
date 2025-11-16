#include "../../include/loader/airport_loader.h"

// len -> max_tokens
void construct_airport(char **attributes, AirportManager* airport_manager, FILE* errors_file, int size_attributes) {
    // if the line contains an error
    int valid = validate_airport(attributes, size_attributes);

    float lat = atof(attributes[4]);
    float lon = atof(attributes[5]);

    if (!valid || lat < -90 || lat > 90 || lon < -180 || lon > 180) {

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    AirportTypes type = string_to_airport_type(attributes[7]);
	Airport* airport = create_airport(attributes[0],
                                     attributes[1],
                                     attributes[2],
                                     attributes[3],
                                     lat,
                                     lon,
                                     attributes[6],
                                     type
                                    );
    if (!airport){
        printf("ERROR: unallocated memory");
        return;
    }

  	add_airport(airport_manager, airport);
}
