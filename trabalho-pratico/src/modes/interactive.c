/* #include "../../include/modes/interactive.h"


int read_line(char* line, size_t s){
	if(!fgets(line, (int)s, stdin)) return 0;
	size_t n = strlen(line);
	if(n>0 && line[n-1] == '\n') line[n-1] = '\0';
	return 1;
}

void interactive(void) {

	//initialize hashtables
	Database* db = create_database();

	// 1 - path
	char* path;
	printf("Introduza o caminho dos ficheiros de dados:");
	fflush(stdout);

	if(!read_line(path, sizeof(path))){
		printf("\n Erro \n");
	}

	loader(db, path);
	printf("Dataset carregado...");
	fflush(stdout);

	// 2 - cmd
	char* cmd;
	printf("Que query deseja executar?");
	fflush(stdout);

	if(!read_line(cmd, sizeof(cmd))){
		printf("\n Erro \n");
	}

	if (strcmp(cmd, "q1") == 0){
		printf("Código do aeroporto:");
		fflush(stdout);

		char* code;

		if(!read_line(code, sizeof(code))){
			printf("\n Erro \n");
		}

		AirportManager* airport_manager = get_airport_manager(db);
		query1(airport_manager, code, stdout);
	}

} */