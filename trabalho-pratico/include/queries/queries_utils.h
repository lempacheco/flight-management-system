#ifndef QUERIES_UTILS_H
#define QUERIES_UTILS_H


#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../loader/loader.h"
#include "../parser/parser.h"
#include "query1.h"

typedef struct command Command;

typedef struct queue Queue;

Queue* create_queue();
void free_queue(Queue* q);
int enqueue(Queue* q, char* value);
char* dequeue(Queue* q);
int reader_input(Queue* q, const char* filepath);
int parse_command(char* line, char* tokens[], int num_tokens);
void execute_command(Queue* q, HashTables* hts);


#endif