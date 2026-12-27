#ifndef QUERIES_H
#define QUERIES_H
#include "dados.h"
#include "output.h"

// número de queries do programa (numeradas de 1 a N_QUERIES)
#define N_QUERIES 6

/**
 * @brief           Resume um produto (nome;categoria;preco_atual;estado;vendedor;unidades_vendidas;receita_gerada).
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      args[0]: id do produto
 * @param n_args    Número de argumentos (sempre 1)
 */
void query1(const Dados *d, Output *o, char *const *args, int n_args);

/**
 * @brief           Faz um top N de produtos mais vendidos (por categoria opcionalmente).
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      N , com categoria opcional.
 * @param n_args    args[0]: N (inteiro positivo); args[1]: categoria (opcional)
 */
void query2(const Dados *d, Output *o, char *const *args, int n_args);

/**
 * @brief           Mostra o detalhe de uma encomenda específica.
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      id da encomenda.
 * @param n_args    1
 */
void query3(const Dados *d, Output *o, char *const *args, int n_args);

/**
 * @brief           Resume as avaliações válidas de um produto (classificacao_media;n_avaliacoes;n1;n2;n3;n4;n5).
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      args[0]: id do produto
 * @param n_args    Número de argumentos (sempre 1)
 */
void query4(const Dados *d, Output *o, char *const *args, int n_args);


/**
 * @brief           Resume a atividade de um cliente: gasto, encomendas, categoria favorita e avaliações
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      args[0]: id do cliente X;
 * @param n_args    Número de argumentos (sempre 1)
 */

 void query5(const Dados *d, Output *o, char *const *args, int n_args);

/**
 * @brief           Recomenda os produtos mais comprados por quem comprou o produto X
 * @param d         Estrutura de dados dos gestores.
 * @param o         Onde a query escreve o resultado (o separador já vem definido)
 * @param args      args[0]: id do produto X; args[1]: N (inteiro positivo)
 * @param n_args    Número de argumentos (sempre 2)
 */
void query6(const Dados *d, Output *o, char *const *args, int n_args);

#endif
