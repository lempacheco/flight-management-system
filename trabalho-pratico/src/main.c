#include "../include/modes/batch.h"

int main(int argv, char** argc){
	if (argv == 0) return 1;
	batch(argc);

	return 0;
}
