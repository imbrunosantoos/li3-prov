#ifndef INDICE_COMPRAS_H
#define INDICE_COMPRAS_H

#include <stdbool.h>
#include <stdint.h>
#include "encomenda.h"

typedef struct indiceCompras IndiceCompras;

/**
 * @brief Cria um índice de compras vazio
 *
 * @return O índice novo, a libertar com indice_compras_destroy, ou NULL se não houver memória
 */
IndiceCompras *indice_compras_create(void);

/**
 * @brief Liberta o índice e tudo o que ele criou
 *
 * Não liberta os ids dos clientes nem dos produtos, porque não são dele: pertencem
 * aos respetivos gestores. Se receber NULL, não faz nada
 *
 * @param ic Índice a destruir
 */
void indice_compras_destroy(IndiceCompras *ic);

/**
 * @brief Regista uma linha de encomenda: o cliente comprou o produto por este subtotal
 *
 * As linhas de encomendas canceladas são ignoradas, porque não contam como compra,
 * mas isso não é um erro(pelo guiao)
 *
 * @param ic             Índice onde registar
 * @param id_cliente     Id do cliente da encomenda
 * @param id_produto     Id do produto da linha
 * @param subtotal_cents Subtotal da linha, em cêntimos (quantidade × preço unitário)
 * @param estado         Estado da encomenda a que a linha pertence
 *
 * @return true se a linha foi tratada (registada, ou ignorada por ser de uma encomenda
 *         cancelada), false se algum argumento for NULL ou se faltar memória
 */
bool indice_compras_registrar(IndiceCompras *ic, const char *id_cliente, const char *id_produto, int64_t subtotal_cents, EstadoEncomenda estado);

/**
 * @brief Arruma o índice depois de registadas todas as linhas
 *
 * Ordena a página de cada cliente por id de produto e junta numa só entrada as compras
 * repetidas do mesmo produto, somando os subtotais, ordena também a página de cada
 * produto por id de cliente e tira os clientes repetidos
 * 
 * @param ic Índice a fechar
 */
void indice_compras_fechar(IndiceCompras *ic);

/**
 * @brief Diz se um cliente comprou um produto numa encomenda não cancelada
 *
 * obs: só depois de usar a funcao indice_compras_fechar
 * 
 * @param ic         Índice onde procurar
 * @param id_cliente Id do cliente
 * @param id_produto Id do produt.
 *
 * @return true se o cliente comprou o produto, false se não comprou, se não tiver
 *         compras nenhumas, ou se algum argumento for NULL
 */
bool indice_compras_comprou(const IndiceCompras *ic, const char *id_cliente, const char *id_produto);

#endif