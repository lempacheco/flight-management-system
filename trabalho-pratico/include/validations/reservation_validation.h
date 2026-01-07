#ifndef RESERVATION_VALIDATION_H
#define RESERVATION_VALIDATION_H

#include <ctype.h>
#include "../database/flight_manager.h"
#include "../database/passenger_manager.h"
#include "../validations/flight_validation.h"
#include "../validations/datetime_validation.h"
#include "../validations/passenger_validation.h"
#include "../validations/utils_validation.h"
#include <glib.h>

int validate_reservation_id(char* reservation_id);
int validate_reservation_flight_ids(char* flight_ids);
int validate_reservation_seat(char* seat);
int validate_reservation_extra_luggage(char* extra_luggage);
int validate_reservation_priority_boarding(char* priority_boarding);
int validate_reservation_valid_flights(char* attributes, FlightManager*);
int validate_reservation_valid_passengers(char* document_number, PassengerManager*);
int validate_reservation(char **attributes, int size_attributes, PassengerManager*, FlightManager*);
char** string_to_reservation_flight_ids(char* s);

/**
 * @brief Valida o identificador de uma reserva.
 *
 * Valida um identificador de reserva sendo este válido se:
 * - Não for NULL;
 * - Tiver exatamente 10 caracteres;
 * - Começar pelo carácter 'R';
 * - Os restantes 9 caracteres forem dígitos numéricos.
 *
 * @param reservation_id String que representa o identificador da reserva.
 * @return 1 se o identificador for válido, 0 caso contrário.
 */
int validate_reservation_id(char* reservation_id);

/**
 * @brief Valida o lugar atribuído a uma reserva.
 *
 * Valida um lugar sendo este válido se:
 * - Tiver 2 ou 3 caracteres;
 * - Começar por um ou dois dígitos;
 * - Terminar com uma letra maiúscula (A–Z).
 *
 * Exemplos válidos: "1A", "12C".
 *
 * @param seat String que representa o lugar.
 * @return 1 se o lugar for válido, 0 caso contrário.
 */
int validate_reservation_seat(char* seat);

/**
 * @brief Valida a indicação de bagagem extra.
 *
 * Valida a indicação de bagagem extra sendo esta considerada válida apenas se for a string "true" ou "false".
 *
 * @param extra_luggage String que indica a extra_luggage.
 * @return 1 se o valor for válido, 0 caso contrário.
 */
int validate_reservation_extra_luggage(char* extra_luggage);

/**
 * @brief Valida a indicação de embarque prioritário.
 *
 * Valida a indicação de embarque prioritário sendo esta considerada válida apenas se for a string "true" ou "false".
 *
 * @param priority_boarding String que indica o priority_boarding.
 * @return 1 se o valor for válido, 0 caso contrário.
 */
int validate_reservation_priority_boarding(char* priority_boarding);

/**
 * @brief Verifica se os voos associados a uma reserva são válidos.
 *
 * Confirma se os voos existem na hashtable e, no caso de dois voos,
 * verifica se o destino do primeiro coincide com a origem do segundo.
 *
 * @param attributes String contendo os identificadores dos voos.
 * @param flight_manager Estrutura que contém a hashtable com os voos.
 * @return 1 se os voos forem válidos, 0 caso contrário.
 */
int validate_reservation_valid_flights(char* attributes, FlightManager* flight_manager);

/**
 * @brief Verifica se o passageiro associado à reserva é válido.
 *
 * Confirma se existe um passageiro na hashtable registado com o número de documento fornecido.
 *
 * @param document_number Número de documento do passageiro.
 * @param passanger_manager Estrutura que contém a hashtable com os passageiros.
 * @return 1 se o passageiro existir, 0 caso contrário.
 */
int validate_reservation_valid_passengers(char* document_number, PassengerManager* passanger_manager);

/**
 * @brief Valida todos os campos de uma reserva.
 *
 * Esta função agrega todas as validações individuais necessárias para
 * confirmar se uma reserva é válida, incluindo:
 * - Identificador da reserva;
 * - Voos;
 * - Passageiro;
 * - Lugar;
 * - Serviços adicionais.
 *
 * @param attributes Vetor de strings com os atributos da reserva.
 * @param size_attributes Número de atributos no vetor.
 * @param passenger_manager Estrutura que gere os passageiros.
 * @param flight_manager Estrutura que gere os voos.
 * @return 1 se a reserva for válida, 0 caso contrário.
 */
int validate_reservation(char **attributes, int size_attributes, PassengerManager* passenger_manager, FlightManager* flight_manager);

/**
 * @brief Valida a lista de identificadores de voos associados a uma reserva.
 *
 * Valida a lista de voos devendo esta estar no formato:
 * - ['FLIGHTID']
 * - ['FLIGHTID1', 'FLIGHTID2']
 *
 * Apenas são permitidos no máximo dois voos.
 *
 * @param flight_ids String contendo os identificadores dos voos.
 * @return 1 se o formato e os identificadores forem válidos, 0 caso contrário.
 */
int validate_reservation_flight_ids(char* flight_ids);

/**
 * @brief Extrai os identificadores de voo de uma string.
 *
 * Converte uma string no formato ['flightid'] ou ['flightid', 'flightid'] num vetor
 * de strings contendo os identificadores dos voos.
 *
 * @param s String com os identificadores dos voos.
 * @return Vetor de strings com os IDs dos voos ,
 *         ou NULL em caso de erro.
 */
char** string_to_reservation_flight_ids(char* s);

#endif
