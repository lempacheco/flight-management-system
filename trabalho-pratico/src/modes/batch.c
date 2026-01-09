#include "../../include/modes/batch.h"

#include <glib.h>
#include <stdio.h>

#include "../../include/loader/loader.h"
#include "../../include/database/database.h"
#include "../../include/queries/query_runner.h"

void batch(char** argc){
    struct timespec start1, end1;
    double elapsed1;

    clock_gettime(CLOCK_REALTIME, &start1);

    printf("%s, %s, %s\n", argc[0], argc[1], argc[2]);

    //initialize hashtables
	Database* db = create_database();

	//load hashtables

    int r = loader(db, argc[1]);

    clock_gettime(CLOCK_REALTIME, &end1);
    elapsed1 = (end1.tv_sec - start1.tv_sec) + (float)(end1.tv_nsec - start1.tv_nsec) / 1000000000;
    printf("Parsing elapsed time: %.6f seconds\n", elapsed1);

    if (r) execute_command(db, argc[2]);

	// destroy hashtables
	destroy_database(db);

}
