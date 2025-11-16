#ifndef QUERY_WRITER_H
#define QUERY_WRITER_H

#include <stdlib.h>
#include <glib.h>
#include <stdio.h>

#include "../loader/loader.h"
#include "../parser/parser.h"
#include "query1.h"
#include "query2.h"
#include "query3.h"

typedef enum query_number {
	cquery1,
	cquery2,
	cquery3
} QueryNumber;

char* create_filename_results(char* results_path, int command_number);

void print_query1(const Query1Result *result, const char* result_path);
void print_query2(const Query2Result *result, const char *result_path, int n);
void print_query3(const Query3Result *result, const char* result_path);

#endif