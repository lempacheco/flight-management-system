#ifndef PASSENGER_VALIDATION_H
#define PASSENGER_VALIDATION_H

#include "../validations/datetime_validation.h"
#include "../validations/utils_validation.h"
#include <ctype.h>

/**
 * @brief Valida o endereço de email de um passageiro.
 *
 * Valida um email sendo este considerado válido se:
 * - Não for NULL;
 * - Contiver exatamente um caracter '@';
 * - O nome de utilizador contiver apenas letras minúsculas, dígitos ou '.';
 * - O domínio estiver no formato <lstring>.<rstring>, onde:
 *   - <lstring> contém apenas letras minúsculas;
 *   - <rstring> contém entre 2 e 3 letras minúsculas.
 *
 * @param email String que representa o endereço de email.
 * @return 1 se o email for válido, 0 caso contrário.
 */
int validate_passenger_email(const char* email);

/**
 * @brief Valida o número de documento de um passageiro.
 *
 * Valida o número de documento sendo este válido se:
 * - Tiver exatamente 9 caracteres;
 * - Todos os caracteres forem dígitos.
 *
 * @param document_number String que representa o número de documento.
 * @return 1 se o número de documento for válido, 0 caso contrário.
 */
int validate_passenger_document_number(char* document_number);
int validate_passenger_gender (const char* gender);
int validate_passenger(char **attributes, int size_attributes, int*);

/**
 * @brief Valida o género de um passageiro.
 *
 * Valida o género sendo este considerado válido apenas se for:
 * - "F" (Feminino),
 * - "M" (Masculino),
 * - "O" (Outro).
 *
 * @param gender String que representa o género do passageiro.
 * @return 1 se o género for válido, 0 caso contrário.
 */
int validate_passenger_gender(const char* gender);

/**
 * @brief Valida todos os campos relevantes de um passageiro.
 *
 * Esta função realiza todas as validações individuais necessárias para confirmar
 * se um passageiro é válido, incluindo:
 * - Número de documento;
 * - Data de nascimento;
 * - Email;
 * - Género.
 *
 * @param attributes Vetor de strings com os atributos do passageiro.
 * @param size_attributes Número de atributos no vetor.
 * @return 1 se o passageiro for válido, 0 caso contrário.
 */
int validate_passenger(char **attributes, int size_attributes);

#endif
