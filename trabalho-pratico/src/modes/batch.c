#include "../../include/modes/batch.h"

// make
//./programa-principal dataset-errors/ input.txt

void batch(char** argc){
    struct timespec start1, end1;
    double elapsed1;
    // Start time
    clock_gettime(CLOCK_REALTIME, &start1);
    // Execute work

    printf("%s, %s, %s\n", argc[0], argc[1], argc[2]);
    printf("Mode: batch\n");
    //initialize hashtables
	Database* db = create_database();

	//load hashtables
	printf("Loading hashtables...\n");
	loader(db, argc[1]);

    clock_gettime(CLOCK_REALTIME, &end1);
    // Elapsed time
    elapsed1 = (end1.tv_sec - start1.tv_sec) + (float)(end1.tv_nsec - start1.tv_nsec) / 1000000000;
    printf("Parsing elapsed time: %.6f seconds\n", elapsed1);

	execute_command(db, argc[2]);

	//destroy hashtables
	destroy_database(db);

 // End time

}
