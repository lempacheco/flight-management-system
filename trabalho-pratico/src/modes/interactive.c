#include "../../include/modes/interactive.h"

int interactive_menu(Database* db) {
    int result = -1;
    int r = 1;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_BLACK, COLOR_MAGENTA);

    bkgd(COLOR_PAIR(1));
    attrset(COLOR_PAIR(1));
    erase();
    refresh();

    int h = 9, w = 50;
    int y = (LINES - h) / 2;
    int x = (COLS - w) / 2;

    WINDOW *win = newwin(h, w, y, x);
    keypad(win, TRUE);

    wbkgd(win, COLOR_PAIR(1));
    attrset(COLOR_PAIR(1));

    const char *title = "Modo Interativo";
    const char *btn_left  = "Tutorial";
    const char *btn_right = "Executar";
    int sel = 0;

    while (r) {

        werase(win);
        box(win, 0, 0);
        mvwprintw(win, 1, (w - (int)strlen(title)) / 2, "%s", title);

        int btn_y = 4;
        int left_x  = (w/2) - strlen(btn_left) - 3;
        int right_x = (w/2) + 3;

        // botão Tutorial
        if (sel == 0) wattron(win, COLOR_PAIR(2));
        mvwprintw(win, btn_y, left_x, "%s", btn_left);
        if (sel == 0) wattroff(win, COLOR_PAIR(2));

        // botão Executar
        if (sel == 1) wattron(win, COLOR_PAIR(2));
        mvwprintw(win, btn_y, right_x, "%s", btn_right);
        if (sel == 1) wattroff(win, COLOR_PAIR(2));

        mvwprintw(win, h-2, 2, "Enter confirma | q sai | <-- --> alterna");
        wrefresh(win);

        int ch = wgetch(win);

        if (ch == KEY_LEFT || ch == 'h')          sel = 0;
        else if (ch == KEY_RIGHT || ch == 'l')    sel = 1;
        else if (ch == '\t')                      sel = 1 - sel;

        else if (ch == '\n' || ch == KEY_ENTER) {

            if (sel == 0) {
                tutorial_window();
            }
            else {
                char path[256] = {0};
                int q = 0;
                char sep = ';';

                execute_window(db, path, sizeof(path), &q, &sep);

                clear();
                refresh();
            }
        }

        else if (ch == 'q' || ch == 27) {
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

/* void show_query_help(int q) {

    const char *title = "Detalhes da Query";
    const char *text  = NULL;

    switch (q) {
        case 1:
            text =
                "Q1 - Resumo de um aeroporto\n"
                "\n"
                "Deve ser fornecido o código do aeroporto.\n";
            break;

        case 2:
            text =
                "Q2 - Aeronaves com mais voos\n"
                "\n"
                "Filtra aeronaves por número mínimo de voos\n"
                "e (opcionalmente) por fabricante.\n"
                "Ordena por número de voos e identificador.\n"
                "\n"
                "Deve ser fornecido o número de aeronaves\n"
                "que devem constar no output, e (opcionalmente)\n"
                "um filtro de fabricante";
            break;

        case 3:
            text =
                "Q3 - Aeroporto com mais partidas entre 2 datas\n"
                "\n"
                "Entre duas datas (inclusive), encontra o\n"
                "aeroporto com mais partidas (voos não\n"
                "cancelados) e o número total de partidas.\n"
                "\n"
                "Deve ser fornecido as datas inicial e final,\n"
                "no formato YYYY-MM-DD.";
            break;

        case 4:
            text =
                "Q4 - Passageiro com mais tempo no top10\n"
                "\n"
                "Semanalmente calcula o top 10 de passageiros\n"
                "com maior valor gasto em reservas.\n"
                "Opcionalmente filtra por intervalo de datas.\n"
                "Devolve o passageiro que mais semanas esteve\n"
                "nesse top 10.\n"
                "\n"
                "Pode receber opcionalmente um filtro de intervalo\n"
                "de datas.";
            break;

        case 5:
            text =
                "Q5 - Companhias aéreas com mais tempo de atraso médio por voo\n"
                "\n"
                "Explicar o que a query 5 faz,\n"
                "\n"
                "Deve ser fornecido o número de companhias\n"
                "aéreas devem constar no output";
            break;

        case 6:
            text =
                "Q6 - Aeroporto com mais chegadas de certa nacionalidade\n"
                "\n"
                "Explicar o que faz\n"
                "\n"
                "Deve ser fornecido a nacionalidade dos passageiros.";
            break;

        default:
            text = "Query invalida.\n";
            break;
    }

    int h = 15;
    int w = 70;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;

    WINDOW *win = newwin(h, w, y, x);
    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    mvwprintw(win, 1, 2, "%s %d", title, q);
    mvwprintw(win, 3, 2, "%s", text);
    mvwprintw(win, h-2, 2, "Prima qualquer tecla para voltar ao tutorial.");

    wrefresh(win);
    wgetch(win);
    delwin(win);
    touchwin(stdscr);
    refresh();
}
 */

void tutorial_window(void) {
    int h = 15;
    int w = 60;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;

    WINDOW *win = newwin(h, w, y, x);
    wbkgd(win, COLOR_PAIR(1));
    attrset(COLOR_PAIR(1));
    box(win, 0, 0);

    mvwprintw(win, 1, 2, "Tutorial - Queries disponíveis");

    mvwprintw(win, 3, 2, "1 - Query 1");
    mvwprintw(win, 4, 2, "2 - Query 2");
    mvwprintw(win, 5, 2, "3 - Query 3");
    mvwprintw(win, 6, 2, "4 - Query 4");
    mvwprintw(win, 7, 2, "5 - Query 5");
    mvwprintw(win, 8, 2, "6 - Query 6");
    mvwprintw(win,10, 2, "q - sair");

    mvwprintw(win,12, 2, "Formato dos datasets: datasets/sem_erros");
    mvwprintw(win,h-2,2, "Prima qualquer tecla para voltar ao menu");

    wrefresh(win);

    wgetch(win);

    delwin(win);
    touchwin(stdscr);
    refresh();
}

void ask_and_read_input(const char* ask, char* out, size_t outsize) {
    if (!ask || !out || outsize == 0) return;

    int h = 10;
    int w = 60;
    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) return;

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    mvwprintw(win, 2, 2, "%s", ask);
    mvwprintw(win, 4, 2, "> ");

    wrefresh(win);

    echo();          /* mostrar input na tela */
    curs_set(1);     /* mostrar cursor */

    mvwgetnstr(win, 4, 4, out, (int)outsize - 1);

    noecho();
    curs_set(0);

    delwin(win);
    clear();
    refresh();
}


void show_message_window(const char* msg){
    if (!msg) return;

    int h = 5;
    int w = (int)strlen(msg) + 8;
    if (w < 40) w = 40;

    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) return;

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    mvwprintw(win, 2, 4, "%s", msg);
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

    int h = 20;
    if (h > maxh) h = maxh;

    int y = (LINES - h) / 2;
    int x = (COLS  - w) / 2;
    if (y < 0) y = 0;
    if (x < 0) x = 0;

    WINDOW *win = newwin(h, w, y, x);
    if (!win) return;

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);

    /* título */
    mvwprintw(win, 1, 2, "%s", title ? title : "Resultado");

    /* imprimir texto linha a linha */
    int row = 3;
    const char *p = text;
    char linebuf[1024];

    while (*p && row < h - 2) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        if (len >= sizeof(linebuf)) len = sizeof(linebuf) - 1;

        memcpy(linebuf, p, len);
        linebuf[len] = '\0';

        /* cortar para caber na janela */
        if ((int)strlen(linebuf) > w - 4) {
            linebuf[w - 4] = '\0';
        }

        mvwprintw(win, row, 2, "%s", linebuf);
        row++;

        if (!nl) break;
        p = nl + 1;
    }

    mvwprintw(win, h - 2, 2, "Prima qualquer tecla para voltar.");
    wrefresh(win);

    wgetch(win);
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

    char buf[64];

    if (path && path_size > 0) {
        ask_and_read_input("Introduza o caminho dos ficheiros de dados:", path, path_size);
    }

    WINDOW *win = newwin(5, 40, (LINES-5)/2, (COLS-40)/2);
    if (!win) return;

    wbkgd(win, COLOR_PAIR(1));
    box(win, 0, 0);
    mvwprintw(win, 2, 4, "A carregar dataset...");
    wrefresh(win);

    loader(db, path);

    delwin(win);
    clear();
    refresh();

    show_message_window("Dataset carregado.");

    if (!query || !separator) return;

    int r = 1;
    while (r) {

        ask_and_read_input("Que query deseja executar? (m para menu)", buf, sizeof(buf));

        if (buf[0] == 'm' || buf[0] == 'M') {
            r = 0;
        } else {

            *query = atoi(buf);

            int v_separator = 0;
            while (!v_separator) {
                ask_and_read_input("Qual formatação deseja utilizar (';' ou '=')?", buf, sizeof(buf));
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
                ask_and_read_input("Qual o codigo do aeroporto?", code_buf, sizeof(code_buf));

                AirportManager     *airport_manager     = get_airport_manager(db);
                ReservationManager *reservation_manager = get_reservation_manager(db);
                FlightManager      *flight_manager      = get_flight_manager(db);

                Airport *result_airport = NULL;
                int arrivals   = 0;
                int departures = 0;

                query1(airport_manager,
                       reservation_manager,
                       flight_manager,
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
                int *result_flight_counts = NULL;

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

                Datetime *d1 = create_datetime(d1_buf, DATE);
                Datetime *d2 = create_datetime(d2_buf, DATE);

                AirportManager *airport_manager = get_airport_manager(db);
                FlightManager  *flight_manager  = get_flight_manager(db);

                Airport *result_airport = NULL;
                int result_count = 0;

                query3(d1, d2, flight_manager, airport_manager,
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

                destroy_datetime(d1);
                destroy_datetime(d2);
                break;
            }

            case 4: {
                char filter_buf[8];
                Datetime *fd1 = NULL;
                Datetime *fd2 = NULL;

                ask_and_read_input("Filtrar por intervalo de datas? (s/n)", filter_buf, sizeof(filter_buf));

                if (filter_buf[0] == 's' || filter_buf[0] == 'S') {
                    char d1_buf[32];
                    char d2_buf[32];

                    ask_and_read_input("Data inicial (YYYY-MM-DD):", d1_buf, sizeof(d1_buf));
                    ask_and_read_input("Data final   (YYYY-MM-DD):", d2_buf, sizeof(d2_buf));

                    fd1 = create_datetime(d1_buf, DATE);
                    fd2 = create_datetime(d2_buf, DATE);
                }

                ReservationManager *reservation_manager = get_reservation_manager(db);
                PassengerManager   *passenger_manager   = get_passenger_manager(db);

                Passenger *result_passenger = NULL;
                int count_top_10 = 0;

                query4(reservation_manager,
                       passenger_manager,
                       fd1,
                       fd2,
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

                if (fd1) destroy_datetime(fd1);
                if (fd2) destroy_datetime(fd2);
                break;
            }

            case 5:
                show_message_window("Query 5 ainda nao implementada no modo interativo.");
                break;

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
                show_message_window("Numero de query invalido (use 1-6 ou m para menu).");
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