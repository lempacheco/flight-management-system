#include "../../include/queries/queries_utils.h"

typedef struct command {
    char *line;
    struct command *next;
} Command;

typedef struct queue {
    Command *front;
    Command *end;
} Queue;

Queue* create_queue() {
    Queue* q = (Queue*) malloc(sizeof(struct queue));
	if (!q) return NULL;
    q->front = q->end = NULL;
    return q;
}

void free_queue(Queue* q) {
    if (!q) return;

    Command* current = q->front;
    while (current != NULL) {
        Command* next = current->next;

        if (current->line)
            free(current->line);

        free(current);

        current = next;
    }

    free(q);
}

int enqueue(Queue* q, char* value) {
	if (!q || !value) return 0;

    Command* new_command = (Command*) malloc(sizeof(struct command));
	if (!new_command) return 0;

    new_command->line = strdup(value);
	if (!new_command->line) {
		free(new_command);
		return 0;
	}
    new_command->next = NULL;

    if (q->end == NULL) { // empty queue
        q->front = q->end = new_command;
        return 1;
    }

    q->end->next = new_command;
    q->end = new_command;
	return 1;
}

char* dequeue(Queue* q){
    if (!q || !q->front) return NULL;

    Command* temp = q->front;
	char* value = temp->line;

	q->front = temp->next;
    if (q->front == NULL)
        q->end = NULL;

    free(temp);
    return value;
}

int reader_input(Queue* q, const char* filepath){
	if (!q || !filepath) return -1;

	FILE* file = fopen(filepath, "r");
	if (!file) {
        return -1;
    }

	char* line = NULL;
	ssize_t read;
	size_t len = 0; // will be set by the getline function when allocating space for the string
	int count = 0;

	while ((read = getline(&line, &len, file)) != -1) {
  		if (read > 0 && line[read - 1] == '\n') {
            line[read - 1] = '\0';
        }

		if (enqueue(q, line) == 0){
			free(line);
			fclose(file);
			return -1;
		}

		count ++;
	}

	free(line);
	fclose(file);

	return count;
}

int parse_command(char* line, char* tokens[], int num_tokens){
	int token_count = 0;
	char* token = string_separator(&line, " ");

	while(token!=NULL && token_count < num_tokens){
		tokens[token_count] = token;
		token_count++;

		token = string_separator(&line, " ");
	}

	return token_count;
}

void execute_command(Queue* q, HashTables* hts){
	if (!q) return;

	while(q->front!=NULL){
		char* tokens [2] = {0};
		char* line = q->front->line;

		int count = parse_command(line, tokens, 2);
    	if (count >= 1 || tokens[0]) {
			if (strcmp(tokens[0], "1") == 0) {
				if (count >= 2 || tokens[1]){
					GHashTable* airport_ht = get_airport_hashTable(hts);
					query1(airport_ht, tokens[1], "resultados/command1_output.txt");
				}
    		}

			// query2 e query3
		}


        char* old_line = dequeue(q);
        if (old_line) free(old_line);

	}

}