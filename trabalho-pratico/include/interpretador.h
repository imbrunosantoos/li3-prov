#ifndef INTERPRETADOR_H
#define INTERPRETADOR_H
#include "dados.h"
#include "output.h"

/**
 * @brief               Função que puxa a query correspondente ou mete '\n' no caso de não haver query correspondente.
 * @param d             As estruturas de Dados para as queries
 * @param o             Onde escrever o resultado
 * @param numero        Número da query
 * @param args          Argumentos da query, sem o número dela
 * @param n_args        O número de campos
 */
void executar_query(const Dados *d, Output *o, int numero, char *const *args, int n_args);

/**
 * @brief               Função que interpreta os comandos das queries.
 * @param d             As estruturas de Dados para as queries
 * @param caminho_input O caminho para o input.txt
 * @param tempos        Array indexado pelo número da query (tempos[1] = Q1, ...) onde se soma o tempo de execução, em segundos. Se for NULL, não mede nada.
 * @return              -1 se der erro, 0 se funcionar.
 */
int interpretar_comandos(const Dados *d, const char *caminho_input, double tempos[]);

#endif
