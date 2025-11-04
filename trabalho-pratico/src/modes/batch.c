#include "../../include/modes/batch.h"

// make
//./programa-principal dataset-errors/ input.txt

void batch(__attribute__ ((unused)) int argv, char** argc){
    printf("Mode: batch\n");
    //initialize hashtables
	HashTables* hts = create_hash_tables();

	//load hashtables
	printf("Loading hashtables...\n");
	loader(hts, argc[1]);

	//initialize queue
	Queue* q = create_queue();

	//fill the queue
	int num_command = reader_input(q, argc[2]); // input.txt
	if (num_command == 0){}
	else {
		execute_command(q, hts);
	}

	free_queue(q);
	//destroy hashtables
	destroy_hash_tables(hts);
}
