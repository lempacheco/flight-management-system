#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"

#ifndef AIRPORT_VALIDATION_H
#define AIRPORT_VALIDATION_H

/**
 * @brief Valida o código IATA de um aeroporto.
 *
 * Valida um código de aeroporto sendo este considerado válido se:
 * - Não for uma string vazia;
 * - Tiver exatamente 3 caracteres;
 * - Todos os caracteres forem letras maiúsculas (A–Z).
 *
 * @param code String que representa o código do aeroporto.
 * @return 1 se o código for válido, 0 caso contrário.
 */
int validate_airport_code(char code[]);

/**
 * @brief Valida o código ICAO de um aeroporto.
 *
 * Valida um código ICAO sendo este considerado válido se:
 * - Tiver exatamente 4 caracteres;
 * - Todos os caracteres forem letras maiúsculas (A–Z).
 *
 * @param icao String que representa o código ICAO.
 * @return 1 se o código for válido, 0 caso contrário.
 */
int validate_icao(char icao[]);

/**
 * @brief Valida sintaticamente uma latitude/longitude.
 *
 * Verifica se a string representa um valor numérico válido, podendo
 * conter sinal negativo e um ponto decimal.
 * Esta função não valida limites geográficos.
 *
 * @param value String que representa a coordenada.
 * @return 1 se a sintaxe for válida, 0 caso contrário.
 */
int validate_latitude_longitude_syntactic(const char* value);

/**
 * @brief Valida a latitude de um aeroporto.
 *
 * Para além da validação sintática, verifica se o valor numérico
 * se encontra no intervalo [-90, 90].
 *
 * @param value String que representa a latitude.
 * @return 1 se a latitude for válida, 0 caso contrário.
 */
int validate_latitude(const char *value);

/**
 * @brief Valida a longitude de um aeroporto.
 *
 * Para além da validação sintática, verifica se o valor numérico
 * se encontra no intervalo [-180, 180].
 *
 * @param value String que representa a longitude.
 * @return 1 se a longitude for válida, 0 caso contrário.
 */
int validate_longitude(const char *value);

/**
 * @brief Valida o tipo de um aeroporto.
 *
 * Os tipos válidos são:
 * - "small_airport"
 * - "medium_airport"
 * - "large_airport"
 * - "heliport"
 * - "seaplane_base"
 *
 * @param type String que representa o tipo de aeroporto.
 * @return 1 se o tipo for válido, 0 caso contrário.
 */
int validate_airport_type(const char* type);

/**
 * @brief Valida todos os campos relevantes de um aeroporto.
 *
 * Esta função agrega as validações individuais necessárias para confirmar
 * se um aeroporto é válido, incluindo:
 * - Código IATA;
 * - Coordenadas geográficas;
 * - Código ICAO;
 * - Tipo de aeroporto.
 *
 * @param attributes Vetor de strings com os atributos do aeroporto.
 * @param size_attributes Número de atributos no vetor.
 * @return 1 se o aeroporto for válido, 0 caso contrário.
 */
int validate_airport(char **attributes, int size_attributes);

/**
 * @brief Validates an airport IATA code.
 *
 * An airport code is considered valid if:
 * - It's not an empty string;
 * - It has exactly 3 characters;
 * - All characters are uppercase letters.
 *
 * @param code String representing the airport code.
 * @return 1 if the code is valid, 0 otherwise.
 */
int validate_airport_code(char code[]);

/**
 * @brief Validates an airport ICAO code.
 *
 * An ICAO code is considered valid if:
 * - It has exactly 4 characters;
 * - All characters are uppercase letters.
 *
 * @param icao String representing the ICAO code.
 * @return 1 if the code is valid, 0 otherwise.
 */
int validate_icao(char icao[]);

/**
 * @brief Syntactically validates a latitude/longitude.
 *
 * Checks whether the string represents a valid numeric value, possibly
 * containing a negative sign and a decimal point.
 *
 * @param value String representing the latutude/longitude.
 * @return 1 if the syntax is valid, 0 otherwise.
 */
int validate_latitude_longitude_syntactic(const char* value);

/**
 * @brief Validates the latitude of an airport.
 *
 * In addition to syntactic validation, this function verifies if
 * the numeric value is within the valid range [-90, 90].
 *
 * @param value String representing the latitude.
 * @return 1 if the latitude is valid, 0 otherwise.
 */
int validate_latitude(const char *value);

/**
 * @brief Validates the longitude of an airport.
 *
 * In addition to syntactic validation, this function verifies if
 * the numeric value is within the valid range [-180, 180].
 *
 * @param value String representing the longitude.
 * @return 1 if the longitude is valid, 0 otherwise.
 */
int validate_longitude(const char *value);

/**
 * @brief Validates the type of an airport.
 *
 * The valid airport types are:
 * - "small_airport"
 * - "medium_airport"
 * - "large_airport"
 * - "heliport"
 * - "seaplane_base"
 *
 * @param type String representing the airport type.
 * @return 1 if the type is valid, 0 otherwise.
 */
int validate_airport_type(const char* type);

/**
 * @brief Validates all relevant airport attributes.
 *
 * This function does all the individual validations required to confirm
 * if an airport is valid, including:
 * - IATA code;
 * - Coordinates;
 * - ICAO code;
 * - Airport type.
 *
 * @param attributes Array of strings containing the airport attributes.
 * @param size_attributes Number of attributes in the array.
 * @return 1 if the airport is valid, 0 otherwise.
 */
int validate_airport(char **attributes, int size_attributes);

#endif
