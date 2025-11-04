#include "../../include/modes/batch.h"

void batch(){
    printf("Mode: batch\n");
    //initialize hashtables
	HashTables* hts = create_hash_tables();

    //load hashtables
    printf("Loading hashtables...\n");
	loader(hts);
	Datetime* initial = create_datetime("2025-04-23 11:23", DATETIME);
	Datetime* final = create_datetime("2025-12-23 11:23", DATETIME);
	query3(initial, final, get_flight_ht(hts), get_airport_ht(hts));

	//destroy hashtables
	destroy_hash_tables(hts);
}
