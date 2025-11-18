#include "../../include/loader/reservation_loader.h"
#include "glib.h"

void construct_reservation(char **attributes, ReservationManager* reservation_manager,PassengerManager* passenger_manager, FlightManager* flight_manager, FILE* errors_file, int size_attributes) {
    GHashTable* passenger_ht = get_all_passengers_by_id(passenger_manager);
    GHashTable* flight_ht = get_all_flights_by_id(flight_manager);

    int valid = validate_reservation(attributes, size_attributes, passenger_ht, flight_ht);

    if (!valid) {

        fprintf(errors_file, "\"");
        int i;
        for (i=0; i<size_attributes-1; i++){
            fprintf(errors_file, "%s\",\"", attributes[i]);
        }
        fprintf(errors_file, "%s", attributes[i]);
        fprintf(errors_file, "\"\n");
        return;
    }

    char** flight_ids= string_to_reservation_flight_ids(attributes[1]);

    if (!flight_ids) {
        fprintf(stderr, "ERROR: no memory for flight_ids\n");
        return;
    }

    int extra_luggage = string_to_bool(attributes[5]);
    int priority_boarding = string_to_bool(attributes[6]);

	Reservation* reservation = create_reservation(attributes[0],
                                     flight_ids,
                                     attributes[2],
                                     attributes[3],
                                     atof(attributes[4]),
                                     extra_luggage,
                                     priority_boarding,
                                     attributes[7]
                                    );

    int i;
    for(i=0; i<2; i++){
        if(flight_ids[i]!= NULL){
            free(flight_ids[i]);
        }
    }
    free(flight_ids);

    if (!reservation){
        printf("ERROR: unallocated memory");
        return;
    }
  	add_reservation(reservation_manager, reservation);
}
