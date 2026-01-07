#ifndef INTERACTIVE_H
#define INTERACTIVE_H

#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>


#include "../../include/database/database.h"
#include "../../include/database/airport_manager.h"
#include "../../include/database/reservation_manager.h"
#include "../../include/database/flight_manager.h"
#include "../../include/loader/loader.h"
#include "../../include/queries/query1.h"
#include "../../include/queries/queries_utils.h"
#include "../../include/io/output.h"

int interactive_menu(Database*);
void tutorial_window(void);
void ask_and_read_input(const char*, char*, size_t);
void show_message_window(const char* msg);
void show_result_window(const char *title, const char *text);
int is_empty_result(const char *s);
void execute_window(Database* db,
                    char* path,
                    size_t path_size,
                    int* query,
                    char* separator);
void interactive(void);

#endif
