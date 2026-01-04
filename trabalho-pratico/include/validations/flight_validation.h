#ifndef FLIGHT_VALIDATION_H
#define FLIGHT_VALIDATION_H

#include <glib.h>
#include "../validations/utils_validation.h"
#include "../validations/datetime_validation.h"
#include "../validations/aircraft_validation.h"
#include "../validations/airport_validation.h"
#include "../validations/utils_validation.h"
#include "../database/aircraft_manager.h"

int validate_flight(char**, int, AircraftManager*, int*);
int validate_flight_syntactic(char **, int, int*);
int validate_flight_id(char*);
int validate_flight_datetime_value(char [],char*, int, int*);
int validate_flight_gate(char*);
int validate_flight_status(char*);
/**
 * @brief Valida todos os atributos de um voo.
 *
 * Esta função contêm a validação sintática e a validação lógica de um voo.
 * Um voo é considerado válido apenas se ambas as validações forem bem-sucedidas.
 *
 * @param attributes Vetor de strings com os atributos do voo.
 * @param size_attributes Número de atributos no vetor.
 * @param aircraft_manager Estrutura que gere as aeronaves.
 * @return 1 se o voo for válido, 0 caso contrário.
 */
int validate_flight(char **attributes, int size_attributes, AircraftManager* aircraft_manager);

/**
 * @brief Realiza a validação sintática dos atributos de um voo.
 *
 * Verifica se cada atributo do voo cumpre as regras de formato, incluindo:
 * - Identificador do voo;
 * - Datas e horas;
 * - Porta de embarque;
 * - Estado do voo;
 * - Códigos de aeroportos;
 * - Identificador da aeronave.
 *
 * @param attributes Vetor de strings com os atributos do voo.
 * @param size_attributes Número de atributos no vetor.
 * @return 1 se todos os atributos forem sintaticamente válidos, 0 caso contrário.
 */
int validate_flight_syntactic(char **attributes, int size_attributes);

/**
 * @brief Valida o identificador de um voo.
 *
 * Valida um identificador de voo sendo este válido se:
 * - Tiver 7 ou 8 caracteres;
 * - Os dois primeiros forem letras maiúsculas;
 * - Os restantes caracteres (exceto o último) forem dígitos.
 *
 * @param id String que representa o identificador do voo.
 * @return 1 se o identificador for válido, 0 caso contrário.
 */
int validate_flight_id(char* id);

/**
 * @brief Valida uma data/hora associada a um voo.
 *
 * Caso o valor seja "N/A", apenas é aceite se o estado do voo for "Cancelled"
 * e se corresponder ao parametro da data real de partida/chegada.
 * Caso contrário, valida o valor como uma data/hora válida.
 *
 * @param value String contendo a data/hora.
 * @param status Estado do voo.
 * @param isActual Indica se a data/hora é real (1) ou prevista (0).
 * @return 1 se o valor for válido, 0 caso contrário.
 */
int validate_flight_datetime_value(char value[], char* status, int isActual);

/**
 * @brief Valida a porta de embarque de um voo.
 *
 * Valida a porta sendo esta considerada válida se contiver apenas dígitos.
 *
 * @param gate String que representa a porta de embarque.
 * @return 1 se a porta for válida, 0 caso contrário.
 */
int validate_flight_gate(char* gate);

/**
 * @brief Valida o estado de um voo.
 *
 * Valida os estados sendo apenas válido se for:
 * - "Cancelled"
 * - "On Time"
 * - "Delayed"
 *
 * @param status String que representa o estado do voo.
 * @return 1 se o estado for válido, 0 caso contrário.
 */
int validate_flight_status(char* status);

/**
 * @brief Realiza a validação lógica de um voo.
 *
 * Esta validação verifica regras de coerência entre atributos, incluindo:
 * - Origem e destino distintos;
 * - Consistência entre estado do voo e datas reais;
 * - Ordem temporal correta entre partidas e chegadas;
 * - Existência da aeronave associada;
 * - Regras específicas para voos atrasados.
 *
 * @param attributes Vetor de strings com os atributos do voo.
 * @param aircraft_manager Estrutura que contêm a hashtable das aeronaves.
 * @return 1 se o voo for logicamente válido, 0 caso contrário.
 */
int validate_flight_logic(char** attributes, AircraftManager* aircraft_manager);

#endif
