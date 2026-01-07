#ifndef UTILS_VALIDATION_H
#define UTILS_VALIDATION_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

/**
 * @brief Valida se todos os parâmetros de um vetor de strings estão preenchidos.
 *
 * Esta função verifica se o vetor de strings recebido é válido e se todos
 * os seus elementos contêm strings não vazias. Um parâmetro é considerado
 * inválido se for NULL ou se corresponder a uma string vazia.
 *
 * @param attributes Vetor de strings a validar.
 * @param size_attributes Número de elementos existentes no vetor.
 *
 * @return Retorna 1 se todos os parâmetros forem válidos (não NULL e não vazios),
 *         ou 0 caso contrário.
 */
int validate_parameter_empty(char** attributes, int size_attributes);

/**
 * @brief Escreve os parametros de um dado invalido num ficheiro de erros
 *
 * Esta função escreve no ficheiro de erros uma linha contendo todos os
 * parâmetros de um dado recebidos, formatados entre aspas e separados por vírgulas.
 * 
 *
 * @param errors_file Ponteiro para o ficheiro onde os erros serão escritos.
 * @param attributes Vetor de strings que contém os parâmetros a escrever.
 * @param size_attributes Número de elementos existentes no vetor.
 *
 * @return Esta função não retorna nenhum valor.
 */
void write_to_error_file(FILE* errors_file, char** attributes, int size_attributes);

#endif
