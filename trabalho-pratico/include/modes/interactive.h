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


/**
 * @brief Starts the interactive window 
 *
 * Contains the code to create, interact and end the window
 * related to the interactive mode.
 *
 * @param db Pointer to the Database structure where  all entities are stored.
 */
int interactive_menu(Database* db);
/* void query_help(int); */
/**
 * @brief Creates tutorial window
 *
 * Creates all elements in the tutorial window,
 *
 * @param db Pointer to the Database structure where  all entities are stored.
 */
void tutorial_window(void);
void ask_and_read_input(const char*, char*, size_t);
void show_message_window(const char* msg);
void show_result_window(const char *title, const char *text);
int is_empty_result(const char *s);
void execute_window(Database* db, char* path, size_t path_size, int* query, char* separator);
void interactive(void);

/**
 * @brief Displays and controls the main interactive menu.
 *
 *Initializes the ncurses environment and displays a centered
 *          interactive menu that allows the user to access the tutorial
 *          or execute queries in interactive mode. Handles keyboard input,
 *          window management, and cleanup of ncurses state.
 *
 * @param db Pointer to the Database structure.
 * @return -1.
 */
int interactive_menu(Database* db);

/**
 * @brief Displays the tutorial window.
 *
 * Opens a ncurses window listing all available queries and basic usage instructions.
 */
void tutorial_window(void);

/**
 * @brief Displays a prompt window and reads user input.
 *
 * Creates a centered ncurses window with a question prompt, enables and stores user input in the provided output buffer.
 *
 * @param ask Prompt message to display.
 * @param out Buffer where the user input will be stored.
 * @param outsize Size of the output buffer.
 */
void ask_and_read_input(const char* ask, char* out, size_t outsize);

/**
 * @brief Displays a temporary message window.
 *
 * Opens a small centered ncurses window displaying a message
 *          for a short period of time before automatically closing it.
 *
 * @param msg Message to display.
 */
void show_message_window(const char* msg);

/**
 * @brief Displays a window with query results.
 *
 * Opens a scroll-limited ncurses window that displays formatted
 *          query output line by line. The window waits for user input
 *          before closing and returning control.
 *
 * @param title Title displayed at the top of the window.
 * @param text Text containing the query results.
 */
void show_result_window(const char *title, const char *text);

/**
 * @brief Checks if a result string is empty or whitespace-only.
 *
 * @details Iterates through the string to determine whether it contains
 *          any visible characters other than whitespace or line breaks.
 *
 * @param s String to analyze.
 * @return 1 if the string is empty or NULL, 0 otherwise.
 */
int is_empty_result(const char *s);

/**
 * @brief Executes the interactive query workflow.
 *
 *Prompts the user for dataset path, loads the dataset,
 *          allows interactive selection and execution of queries,
 *          gathers required parameters, and displays formatted results
 *          using ncurses windows.
 *
 * @param db Pointer to the Database structure.
 * @param path Buffer to store the dataset path.
 * @param path_size Size of the path buffer.
 * @param query Pointer to store the selected query number.
 * @param separator Pointer to store the chosen output separator.
 */
void execute_window(Database* db,
                    char* path,
                    size_t path_size,
                    int* query,
                    char* separator);

/**
 * @brief Entry point for interactive mode.
 *
 *Creates the database, launches the interactive menu,
 *          and ensures proper cleanup of all allocated resources
 *          after exiting interactive mode.
 */
void interactive(void);

#endif
