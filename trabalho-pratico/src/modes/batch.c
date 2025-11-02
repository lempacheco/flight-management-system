#include "../../include/modes/batch.h"

void batch(){
    //initialize hashtables
	HashTables* hts = create_hash_tables();

	//load hashtables
	loader(hts);

	//initialize queue
	Queue* q = create_queue();

	//fill the queue
	int num_command = reader_input(q, "input.txt");
	if (num_command == 0){}
	else {
		execute_command(q, hts);
	}

	free_queue(q);
	//destroy hashtables
	destroy_hash_tables(hts);
}
