#include "../../include/loader/passenger_loader.h"

void construct_passenger(char **attributes, PassengerManager* passenger_manager, FILE* errors_file, int size_attributes) {

    Gender gender = string_to_gender(attributes[5]);
    int valid = validate_passenger(attributes, size_attributes);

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

    Datetime* date = create_datetime(attributes[3], DATE);

	Passenger* passenger = create_passenger(
									attributes[0],
                                    attributes[1],
                                    attributes[2],
                                    date,
                                    attributes[4],
                                    gender,
                                    attributes[6],
                                    attributes[7],
                                    attributes[8],
                                    attributes[9]
                                	);
    if (!passenger){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_passenger(passenger_manager, passenger);
}
