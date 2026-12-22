#ifndef INDICE_COMPRAS_H
#define INDICE_COMPRAS_H

#include <stdbool.h>
#include "encomenda.h"

typedef struct indiceCompras IndiceCompras;


/**
 * @brief Função que o índice chama para cada id de uma página
 *
 * É o tipo da função que se passa ao indice_compras_para_cada_comprador e ao
 * indice_compras_para_cada_produto_comprado
 *
 * @param id    Id do cliente ou do produto, só para leitura
 * 
 * @param extra O mesmo ponteiro que quem chamou passou ao índice 
 */

typedef void (*VisitarId)(const char *id, void *extra);

/**
 * @brief Cria um índice de compras vazio
 *
 * @return O índice novo, a libertar com indice_compras_destroy, ou NULL se não houver memória
 */
IndiceCompras *indice_compras_create(void);

/**
 * @brief Liberta o índice e tudo o que ele criou
 *
 * Não liberta os ids dos clientes nem dos produtos, porque não são dele-pertencem às encomendas
 * e aos produtos de onde vieram  Se receber NULL, não faz nada
 *
 * @param ic Índice a destruir
 */
void indice_compras_destroy(IndiceCompras *ic);

/**
 * @brief Regista uma linha de encomenda: o cliente comprou este produto
 *
 * As linhas de encomendas canceladas são ignoradas, porque não contam como compra,
 * mas isso não é um erro(tal como no gestor de estatisticas)
 *
 * @param ic             Índice onde registar
 * @param id_cliente     Id do cliente da encomenda
 * @param id_produto     Id do produto da linha
 * @param estado         Estado da encomenda a que a linha pertence
 *
 * @return true se a linha foi tratada (registada, ou ignorada por ser de uma encomenda
 *         cancelada), false se algum argumento for NULL
 */
bool indice_compras_registrar(IndiceCompras *ic, const char *id_cliente, const char *id_produto, EstadoEncomenda estado);

/**
 * @brief Arruma o índice depois de registadas todas as linhas
 *
 * Ordena a página de cada cliente por id de produto e a página de cada produto por id
 * de cliente, tirando os repetidos (um produto comprado em várias encomendas conta uma vez)
 * 
 * @param ic Índice a fechar
 */
void indice_compras_fechar(IndiceCompras *ic);

/**
 * @brief Diz se um cliente comprou um produto numa encomenda não cancelada
 *
 * Só dá respostas certas depois do indice_compras_fechar
 * 
 * @param ic         Índice onde procurar
 * @param id_cliente Id do cliente
 * @param id_produto Id do produto
 *
 * @return true se o cliente comprou o produto, false se não comprou, se não tiver
 *         compras nenhumas, ou se algum argumento for NULL
 */
bool indice_compras_comprou(const IndiceCompras *ic, const char *id_cliente, const char *id_produto);

/**
 * @brief Chama uma função para cada cliente que comprou um produto
 *
 * Os clientes vêm por ordem crescente de id, sem repetidos, e só contam as encomendas não
 * canceladas, quem chama nunca recebe a página-lê os ids um a um.
 *
 * @param ic         Índice onde procurar
 * @param id_produto Id do produto
 * @param funcao     Função chamada uma vez por cliente, com o id do cliente e o extra
 * @param extra      Ponteiro entregue à funcao em cada chamada (pode ser NULL)
 */
void indice_compras_para_cada_comprador(const IndiceCompras *ic, const char *id_produto, VisitarId funcao, void *extra);

/**
 * @brief Chama uma função para cada produto que um cliente comprou
 *
 * Os produtos vêm por ordem crescente de id, sem repetidos, e só contam as encomendas não
 * canceladas, quem chama nunca recebe a página: lê os ids um a um.
 * O id entregue é o do próprio Produto: o mesmo produto chega sempre com o mesmo ponteiro
 * (a Q6 compara os produtos por endereço e depende disto)
 * @param ic         Índice onde procurar
 * @param id_cliente Id do cliente
 * @param funcao     Função chamada uma vez por produto, com o id do produto e o extra
 * @param extra      Ponteiro entregue à funcao em cada chamada (pode ser NULL)
 */

void indice_compras_para_cada_produto_comprado(const IndiceCompras *ic, const char *id_cliente, VisitarId funcao, void *extra);

#endif