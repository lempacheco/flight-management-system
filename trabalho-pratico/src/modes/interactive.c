#include "../../include/modes/interactive.h"

#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

#include "../../include/database/airport_manager.h"
#include "../../include/database/reservation_manager.h"
#include "../../include/database/flight_manager.h"
#include "../../include/loader/loader.h"
#include "../../include/queries/query1.h"
#include "../../include/queries/query2.h"
#include "../../include/queries/query3.h"
#include "../../include/queries/query4.h"
#include "../../include/queries/query5.h"
#include "../../include/queries/query6.h"
#include "../../include/queries/query_runner.h"
#include "../../include/io/output.h"

#define DEFAULT_DATASET_DIR "datasets/sem_erros"

int interactive_menu(Database* db) {
    int result = -1;
    int r = 1;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    start_color();
    init_pair(1, COLOR_WHITE,   COLOR_BLACK);
    init_pair(2, COLOR_BLACK,   COLOR_MAGENTA);

    bkgd(COLOR_PAIR(1));
    attrset(COLOR_PAIR(1));
    erase();
    refresh();

    int h = 9, w = 50;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;

    WINDOW *win = newwin(h, w, y, x);
    keypad(win, TRUE);
    wbkgd(win, COLOR_PAIR(1));

    const char *title     = "Modo Interativo";
    const char *btn_left  = "Tutorial";
    const char *btn_right = "Executar";
    int sel = 0;

    while (r) {

        werase(win);
        box(win, 0, 0);

        mvwprintw(win, 1, (w - (int)strlen(title)) / 2, "%s", title);

        int btn_y   = 4;
        int left_x  = (w / 2) - (int)strlen(btn_left)  - 3;
        int right_x = (w / 2) + 3;

        // Tutorial
        if (sel == 0) wattron(win, COLOR_PAIR(2));
        mvwprintw(win, btn_y, left_x, "%s", btn_left);
        if (sel == 0) wattroff(win, COLOR_PAIR(2));

        // Executar
        if (sel == 1) wattron(win, COLOR_PAIR(2));
        mvwprintw(win, btn_y, right_x, "%s", btn_right);
        if (sel == 1) wattroff(win, COLOR_PAIR(2));

        mvwprintw(win, h - 2, 2, "Enter: confirma | q: sai | <- ->  : alterna");

        wrefresh(win);

        int ch = wgetch(win);

        if (ch == KEY_LEFT) {
            sel = 0;
        } else if (ch == KEY_RIGHT) {
            sel = 1;
        } else if (ch == '\t') {
            sel = 1 - sel;
        } else if (ch == '\n' || ch == KEY_ENTER) {

            if (sel == 0) {
                tutorial_window();
            } else {
                char path[256] = {0};
                int  q   = 0;
                char sep = ';';

                execute_window(db, path, sizeof(path), &q, &sep);

                // depois de executar, volta ao menu principal
                erase();
                refresh();
            }
        } else if (ch == 'q' || ch == 27) {
            r = 0;
        }
    }

    delwin(win);
    curs_set(1);
    echo();
    nocbreak();
    endwin();

    return result;
}

void tutorial_window(void) {
    int h = 15;
    int w = 60;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;

    WINDOW *win = newwin(h, w, y, x);
    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    mvwprintw(win, 1, 2, "Tutorial - Queries disponiveis");

    mvwprintw(win, 3, 2, "1 - Query 1");
    mvwprintw(win, 4, 2, "2 - Query 2");
    mvwprintw(win, 5, 2, "3 - Query 3");
    mvwprintw(win, 6, 2, "4 - Query 4");
    mvwprintw(win, 7, 2, "5 - Query 5");
    mvwprintw(win, 8, 2, "6 - Query 6");
    mvwprintw(win,10, 2, "q - sair");

    mvwprintw(win,12, 2, "Diretoria por omissão: " DEFAULT_DATASET_DIR);
    mvwprintw(win,h-2, 2, "Prima qualquer tecla para voltar ao menu");

    wrefresh(win);
    wgetch(win);

    delwin(win);
    touchwin(stdscr);
    refresh();
}

int ask_and_read_input(const char* ask, char* out, size_t outsize) {
    if (!ask || !out || outsize == 0) return 0;

    int h = 10;
    int w = 60;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) return 0;

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    /* imprimir `ask` linha a linha, respeitando '\n' e alinhando na coluna 2 */
    int row = 2;
    const char *start = ask;
    const char *p = ask;

    while (1) {
        if (*p == '\n' || *p == '\0') {
            int len = (int)(p - start);
            if (len > 0) {
                mvwprintw(win, row, 2, "%.*s", len, start);
            }
            row++;
            if (*p == '\0') break;
            start = p + 1;
        }
        p++;
    }

    mvwprintw(win, 4, 2, "> ");

    wrefresh(win);

    echo();
    curs_set(1);

    mvwgetnstr(win, 4, 4, out, (int)outsize - 1);

    noecho();
    curs_set(0);

    delwin(win);
    clear();
    refresh();

    return 1;
}

void show_message_window(const char* msg){
    if (!msg) return;

    // separar msg em linhas
    int line_count = 1;
    int max_len = 0;
    for (const char *p = msg; *p; p++) {
        if (*p == '\n') line_count++;
    }

    char **lines = malloc(sizeof(char*) * line_count);
    if (!lines) return;

    int idx = 0;
    const char *start = msg;
    const char *p = msg;

    while (1) {
        if (*p == '\n' || *p == '\0') {
            size_t len = (size_t)(p - start);
            char *line = malloc(len + 1);
            if (!line) {
                for (int i = 0; i < idx; i++) free(lines[i]);
                free(lines);
                return;
            }
            memcpy(line, start, len);
            line[len] = '\0';
            lines[idx++] = line;
            if ((int)len > max_len) max_len = (int)len;

            if (*p == '\0') break;
            start = p + 1;
        }
        p++;
    }

    int h = line_count + 4;
    int w = max_len + 4;
    if (w < 40) w = 40;

    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) {
        for (int i = 0; i < line_count; i++) free(lines[i]);
        free(lines);
        return;
    }

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    for (int i = 0; i < line_count; i++) {
        mvwprintw(win, 1 + i, 2, "%s", lines[i]);
        free(lines[i]);
    }
    free(lines);

    wrefresh(win);
    napms(1500);

    delwin(win);
    clear();
    refresh();
}


void show_result_window(const char *title, const char *text) {
    if (!text) return;

    int maxw = COLS - 4;
    int maxh = LINES - 4;

    int w = 80;
    if (w > maxw) w = maxw;
    if (w < 40)  w = 40;

    int h = 20;
    if (h > maxh) h = maxh;
    if (h < 10)  h = 10;

    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) return;

    keypad(win, TRUE);
    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    int line_count = 1;
    for (const char *p = text; *p; p++) {
        if (*p == '\n') line_count++;
    }

    char **lines = malloc(sizeof(char*) * line_count);
    if (!lines) {
        mvwprintw(win, 1, 2, "%s", title ? title : "Resultado");
        mvwprintw(win, 3, 2, "Erro de memoria (scroll).");
        mvwprintw(win, h - 2, 2, "Prima qualquer tecla para voltar.");
        wrefresh(win);
        wgetch(win);
        delwin(win);
        clear();
        refresh();
        return;
    }

    int idx = 0;
    const char *start = text;
    const char *p = text;
    while (1) {
        if (*p == '\n' || *p == '\0') {
            size_t len = (size_t)(p - start);
            char *line = malloc(len + 1);
            if (!line) {
                for (int i = 0; i < idx; i++) free(lines[i]);
                free(lines);
                mvwprintw(win, 1, 2, "%s", title ? title : "Resultado");
                mvwprintw(win, 3, 2, "Erro de memoria (linhas).");
                mvwprintw(win, h - 2, 2, "Prima qualquer tecla para voltar.");
                wrefresh(win);
                wgetch(win);
                delwin(win);
                clear();
                refresh();
                return;
            }
            memcpy(line, start, len);
            line[len] = '\0';
            lines[idx++] = line;

            if (*p == '\0') break;
            start = p + 1;
        }
        p++;
    }
    line_count = idx;

    int content_top    = 3;
    int content_bottom = h - 3;
    int view_rows      = content_bottom - content_top + 1;
    if (view_rows < 1) view_rows = 1;

    int offset = 0;

    while (1) {
        werase(win);
        box(win, 0, 0);

        mvwprintw(win, 1, 2, "%s", title ? title : "Resultado");

        mvwprintw(win, h - 2, 2,
                  "scroll | b: voltar | (%d/%d)",
                  (line_count == 0 ? 0 : offset + 1),
                  (line_count == 0 ? 0 : line_count));

        for (int row = 0; row < view_rows; row++) {
            int li = offset + row;
            if (li >= line_count) break;

            int maxlen = w - 4;
            if (maxlen < 1) maxlen = 1;

            mvwprintw(win, content_top + row, 2, "%.*s", maxlen, lines[li]);
        }

        wrefresh(win);

        int ch = wgetch(win);

        if (ch == 'b') {
            break;
        } else if (ch == KEY_DOWN) {
            if (offset + view_rows < line_count) offset++;
        } else if (ch == KEY_UP) {
            if (offset > 0) offset--;
        }
    }

    for (int i = 0; i < line_count; i++) free(lines[i]);
    free(lines);

    delwin(win);
    clear();
    refresh();
}


int is_empty_result(const char *s) {
    if (!s) return 1;

    while (*s) {
        if (*s != '\n' && *s != '\r' &&
            *s != ' '  && *s != '\t') {
            return 0;
        }
        s++;
    }
    return 1;
}

void execute_window(Database* db, char* path, size_t path_size, int* query, char* separator) {

    int rloader = 0;
    if (path && path_size > 0) {
        while (!rloader) {
            if (!ask_and_read_input(
                    "Introduza o caminho dos ficheiros de dados\n"
                    "(Enter = default, 'm' para menu):",
                    path,
                    path_size)) {
                show_message_window("Voltando para o menu...");
                return;
            }

            // m ou M voltar ao menu
            if ((path[0] == 'm' || path[0] == 'M') && path[1] == '\0') {
                show_message_window("Voltando para o menu...");
                return;
            }

            // enter: diretoria por omissão
            if (path[0] == '\0') {
                strncpy(path, DEFAULT_DATASET_DIR, path_size - 1);
                path[path_size - 1] = '\0';

                char msg[256];
                snprintf(msg, sizeof(msg),
                         "A usar diretoria por omissão:\n%s",
                         path);
                show_message_window(msg);
            }

            struct stat st;
            if (stat(path, &st) == 0) {

                WINDOW *win = newwin(5, 40, (LINES-5)/2, (COLS-40)/2);
                if (!win) return;

                wbkgd(win, COLOR_PAIR(1));
                box(win, 0, 0);
                mvwprintw(win, 2, 4, "A carregar dataset...");
                wrefresh(win);

                rloader = loader(db, path);

                delwin(win);
                clear();
                refresh();

            } else  {
                show_message_window("Caminho invalido. Verifique e tente novamente.");
            }

            if (rloader == 0) show_message_window("Caminho invalido. Verifique e tente novamente.");
        }
    }

    show_message_window("Dataset carregado.");

    if (!query || !separator) return;

    int r = 1;
    while (r) {

        char buf[64];

        if (!ask_and_read_input("Que query deseja executar? (1-6, 'm' para menu)", buf, sizeof(buf))) {
            show_message_window("Voltando para o menu...");
            return;
        }

        if (buf[0] == 'm' || buf[0] == 'M') {
            r = 0;
        } else {

            *query = atoi(buf);

            int v_separator = 0;
            while (!v_separator) {
                if (!ask_and_read_input("Qual formatacao deseja utilizar (';' ou '=')?", buf, sizeof(buf))) {
                    show_message_window("Voltando para o menu...");
                    return;
                }
                if (buf[0] == ';' || buf[0] == '=') {
                    *separator = buf[0];
                    v_separator = 1;
                } else {
                    show_message_window("Valor invalido. Use ';' ou '='.");
                }
            }

            switch (*query) {
            case 1: {
                char code_buf[32];
                if (!ask_and_read_input("Qual o codigo do aeroporto?", code_buf, sizeof(code_buf))) {
                    show_message_window("Voltando para o menu...");
                    return;
                }

                AirportManager *airport_manager = get_airport_manager(db);

                Airport *result_airport = NULL;
                int arrivals   = 0;
                int departures = 0;

                query1(airport_manager,
                       code_buf,
                       &result_airport,
                       &arrivals,
                       &departures);

                char *out = format_output_query1(&result_airport,
                                                 &arrivals,
                                                 &departures,
                                                 *separator);

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 1", out);
                    free(out);
                }
                break;
            }

            case 2: {
                char min_buf[10];
                char manuf_buf[128];

                ask_and_read_input("Numero minimo de voos?", min_buf, sizeof(min_buf));
                ask_and_read_input("Fabricante (0 = todos)?", manuf_buf, sizeof(manuf_buf));

                int min_flights = atoi(min_buf);

                char *manufacturer = NULL;
                if (manuf_buf[0] != '\0' && !(manuf_buf[0] == '0' && manuf_buf[1] == '\0')) {
                    manufacturer = strdup(manuf_buf);
                    if (!manufacturer) {
                        show_message_window("Erro de memoria.");
                        break;
                    }
                }

                AircraftManager *aircraft_manager = get_aircraft_manager(db);
                int len_res = 0;
                Aircraft **result_aircrafts = NULL;
                int *result_flight_counts   = NULL;

                query2(aircraft_manager,
                       min_flights,
                       manufacturer,
                       &len_res,
                       &result_aircrafts,
                       &result_flight_counts);

                char *out = format_output_query2(&len_res,
                                                 &result_aircrafts,
                                                 &result_flight_counts,
                                                 *separator);

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 2", out);
                    free(out);
                }

                free(result_aircrafts);
                free(result_flight_counts);
                free(manufacturer);
                break;
            }

            case 3: {
                char d1_buf[32];
                char d2_buf[32];

                ask_and_read_input("Data inicial (YYYY-MM-DD):", d1_buf, sizeof(d1_buf));
                ask_and_read_input("Data final   (YYYY-MM-DD):", d2_buf, sizeof(d2_buf));

                AirportManager *airport_manager = get_airport_manager(db);
                FlightManager  *flight_manager  = get_flight_manager(db);

                Airport *result_airport = NULL;
                int result_count = 0;

                query3(d1_buf, d2_buf, flight_manager, airport_manager,
                       &result_airport, &result_count);

                char *out = format_output_query3(&result_airport,
                                                 &result_count,
                                                 *separator);

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 3", out);
                    free(out);
                }

                break;
            }

            case 4: {
                char filter_buf[8];

                ask_and_read_input("Filtrar por intervalo de datas? (s/n)", filter_buf, sizeof(filter_buf));

                char d1_buf[32] = "";
                char d2_buf[32] = "";
                if (filter_buf[0] == 's' || filter_buf[0] == 'S') {
                    ask_and_read_input("Data inicial (YYYY-MM-DD):", d1_buf, sizeof(d1_buf));
                    ask_and_read_input("Data final   (YYYY-MM-DD):", d2_buf, sizeof(d2_buf));
                }

                ReservationManager *reservation_manager = get_reservation_manager(db);
                PassengerManager   *passenger_manager   = get_passenger_manager(db);

                Passenger *result_passenger = NULL;
                int count_top_10 = 0;

                query4(reservation_manager,
                       passenger_manager,
                       d1_buf,
                       d2_buf,
                       &result_passenger,
                       &count_top_10);

                char *out = format_output_query4(&result_passenger,
                                                 &count_top_10,
                                                 *separator);

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 4", out);
                    free(out);
                }

                break;
            }

            case 5: {
                char n_buf[10];
                ask_and_read_input("Top N companhias:", n_buf, sizeof(n_buf));

                int n = atoi(n_buf);
                if (n <= 0) {
                    show_message_window("Valor invalido.");
                    break;
                }

                FlightManager* flight_manager = get_flight_manager(db);

                char **result_airlines   = NULL;
                int  *result_delay_count = NULL;
                float* result_avg_delay  = NULL;
                int len_res = 0;

                query5(flight_manager,
                       n,
                       &result_airlines,
                       &result_delay_count,
                       &result_avg_delay,
                       &len_res);

                char *out = format_output_query5(result_airlines,
                                                 result_delay_count,
                                                 result_avg_delay,
                                                 n,
                                                 len_res,
                                                 *separator);

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 5", out);
                    free(out);
                }

                if (result_airlines) {
                    for (int i = 0; i < n && i < len_res; i++) {
                        free(result_airlines[i]);
                    }
                    free(result_airlines);
                }
                free(result_delay_count);
                free(result_avg_delay);

                break;
            }

            case 6: {
                char nat_buf[128];
                ask_and_read_input("Nacionalidade:", nat_buf, sizeof(nat_buf));

                char *nationality = NULL;
                if (nat_buf[0] != '\0') {
                    nationality = strdup(nat_buf);
                    if (!nationality) {
                        show_message_window("Erro de memoria.");
                        break;
                    }
                }

                ReservationManager *reservation_manager = get_reservation_manager(db);
                FlightManager      *flight_manager      = get_flight_manager(db);
                PassengerManager   *passenger_manager   = get_passenger_manager(db);

                char *result_code = NULL;
                int   result_arrival_count = 0;

                query6(flight_manager,
                       passenger_manager,
                       reservation_manager,
                       nationality,
                       &result_code,
                       &result_arrival_count);

                char *out = NULL;
                if (result_code != NULL) {
                    out = format_output_query6(result_code,
                                               &result_arrival_count,
                                               *separator);
                }

                if (is_empty_result(out)) {
                    show_message_window("Sem resultado.");
                } else {
                    show_result_window("Query 6", out);
                    free(out);
                }

                free(nationality);
                free(result_code);
                break;
            }

            default:
                show_message_window("Numero de query invalido (use 1-6 ou 'm' para menu).");
                break;
            }
        }
    }
}


void interactive(){

    Database* db = create_database();
    if (!db) return;
    interactive_menu(db);
    destroy_database(db);
}