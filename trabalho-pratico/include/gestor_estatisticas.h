#ifndef GESTOR_ESTATISTICAS_H
#define GESTOR_ESTATISTICAS_H

#include <stdint.h>
#include <stdbool.h>
#include "linha_encomenda.h"
#include "encomenda.h"
#include "gestor_produtos.h"

typedef struct gestorEstatisticas GestorEstatisticas;

/**
 * @brief Cria um gestor de estatísticas vazio
 * 
 * @return Ponteiro para o novo gestor, a libertar com gestor_estatisticas_destroy,
 *         ou NULL se não houver memória
 */

GestorEstatisticas *gestor_estatisticas_create(void);

/**
 * @brief       Liberta o gestor de estatísticas começando pelo array de gastos
 * @param ge    O gestor a ser destruido
 */
void gestor_estatisticas_destroy(GestorEstatisticas *ge);

/**
 * @brief Destrói o gestor e todas as estatísticas que ele contém
 *
 * @param ge Gestor a destruir (se for NULL não faz nada)
 */

void gestor_estatisticas_destroy(GestorEstatisticas *ge);


/**
 * @brief Acumula uma linha de encomenda nas estatísticas do seu produto
 *
 * Soma a quantidade e o subtotal da linha as estatísticas do produto, criando elas
 * na primeira venda(as linhas de encomendas canceladas não contam para as
 * estatísticas mas são aceites)
 *
 * @param ge Gestor onde acumular
 * @param le Linha de encomenda válida
 * @param estado Estado da encomenda a que a linha pertence
 *
 * @return true se a linha foi tratada false se o gestor ou a linha forem NULL
 */

bool gestor_estatisticas_registrar_linha(GestorEstatisticas *ge, const LinhaEncomenda *le, EstadoEncomenda estado);

/**
 * @brief Devolve as unidades vendidas de um produto
 *
 * @param ge Gestor a consultar
 * @param id Identificador do produto
 *
 * @return Soma das quantidades das linhas não canceladas do produto ou 0 se o
 *         produto não tiver vendas, não existir ou algum argumento for NULL
 */

int gestor_estatisticas_get_unidades(const GestorEstatisticas *ge, const char *id);

/**
 * @brief Devolve a receita gerada por um produto, em cêntimos
 *
 * @param ge Gestor a consultar
 * @param id Identificador do produto
 *
 * @return Soma de quantidade * preco_unitario das linhas não canceladas do produto,
 *         em cêntimos, ou 0 se o produto não tiver vendas não existir ou algum
 *         argumento for NULL
 */

int64_t gestor_estatisticas_get_receita_cents(const GestorEstatisticas *ge, const char *id);

/**
 * @brief Constrói o ranking de todos os produtos (unidades vendidas desc, id asc). Chamar uma vez, depois da carga.
 *
 * @param ge Gestor onde guardar o ranking
 * @param gp Gestor com todos os produtos válidos (também os que não têm vendas)
 *
 * @return true se o ranking foi construído, false se não houver produtos, faltar memória ou algum argumento for NULL
 */

bool gestor_estatisticas_construir_ranking(GestorEstatisticas *ge, const GestorProdutos *gp);

/**
 * @brief Devolve quantos produtos tem o ranking
 *
 * @param ge Gestor a consultar
 *
 * @return Número de produtos no ranking (0 se ainda não foi construído)
 */

int gestor_estatisticas_ranking_num(const GestorEstatisticas *ge);

/**
 * @brief Devolve o produto na posição i do ranking (0 é o mais vendido)
 *
 * @param ge Gestor a consultar
 * @param i  Posição no ranking
 *
 * @return O produto, ou NULL se i estiver fora do ranking. Pertence ao gestor de produtos: não libertar
 */
const Produto *gestor_estatisticas_ranking_get(const GestorEstatisticas *ge, int i);


/**
 * @brief               Soma uma avaliação válida aos contadores do produto e do cliente
 * @param ge            Gestor onde somar
 * @param id_cliente    Id do cliente (o que está guardado no próprio Cliente, usado como chave sem cópia)
 * @param id_produto    Id do produto
 * @param classificacao Classificação de 1 a 5
 * @return              true se a avaliação foi registada, false se algum argumento for inválido
 */
bool gestor_estatisticas_registrar_avaliacao(GestorEstatisticas *ge, const char *id_cliente, const char *id_produto, int classificacao);

/**
 * @brief               Incrementa o número de encomendas de um dado cliente 
 * @param ge            Gestor onde incrementar
 * @param id_cliente    Id do cliente em questão
 * @param estado        Estado da encomenda
 * @return              true se a encomenda foi registada, false se algum argumento for inválido. Uma encomenda cancelada também devolve true, mas não é contada
 */
bool gestor_estatisticas_registrar_encomenda(GestorEstatisticas *ge, const char *id_cliente, EstadoEncomenda estado);

/**
 * @brief               Adiciona quanto um cliente gastou numa categoria ao gasto dessa categoria
 * @param ge            Gestor de estatisticas
 * @param id_cliente    O id do cliente que gastou
 * @param categoria     A categoria em questão. O texto não é copiado.
 * @param cents         O gasto
 * @param estado        O estado da encomenda em questão porque só encomendas não canceladas é que contam
 * @return              true se o gasto foi registado, false se algum argumento for inválido. Uma cancelada também devolve true mas não conta.
 */
bool gestor_estatisticas_registrar_gasto(GestorEstatisticas *ge, const char *id_cliente, const char *categoria, int64_t cents, EstadoEncomenda estado);

/**
 * @brief Devolve o número de encomendas de um dado cliente
 * @param ge O gestor de estatísticas
 * @param id O id do cliente
 * @return Devolve o número de encomendas não canceladas ou 0 se algum argumento for inválido
 */
int gestor_estatisticas_get_n_encomendas(const GestorEstatisticas *ge , const char *id);

/**
 * @brief Calcula o total gasto de todas as categorias em cents de um dado cliente
 * @param ge O gestor de estatísticas
 * @param id O id do cliente
 * @return Devolve o total em cents que o cliente gastou nas diferentes categorias ou 0 se algum argumento for inválido 
 */
int64_t gestor_estatisticas_get_gasto_cents(const GestorEstatisticas *ge, const char *id);

 /**
 * @brief Calcula a categoria favorita de um dado cliente
 * @param ge O gestor de estatísticas
 * @param id O id do cliente
 * @return Devolve a categoria favorita do cliente ou "" se algum argumento for inválido ou se o cliente não tiver gastos
 */
const char *gestor_estatisticas_get_categoria_favorita(const GestorEstatisticas *ge, const char *id);

/**
 * @brief Devolve quantas avaliações com um dado número de estrelas um produto recebeu
 * @param ge       Gestor a consultar
 * @param id       Id do produto
 * @param estrelas Número de estrelas, de 1 a 5
 * @return Número de avaliações, ou 0 se não houver
 */
int gestor_estatisticas_get_n_aval_produto(const GestorEstatisticas *ge, const char *id, int estrelas);

/**
 * @brief Devolve a soma das classificações que um produto recebeu (para a média)
 * @param ge Gestor a consultar
 * @param id Id do produto
 * @return Soma das classificações, ou 0 se não houver avaliações
 */
int gestor_estatisticas_get_soma_aval_produto(const GestorEstatisticas *ge, const char *id);

/**
 * @brief Devolve quantas avaliações um cliente fez
 * @param ge Gestor a consultar
 * @param id Id do cliente
 * @return Número de avaliações, ou 0 se não houver
 */
int gestor_estatisticas_get_n_aval_cliente(const GestorEstatisticas *ge, const char *id);

/**
 * @brief Devolve a soma das classificações que um cliente deu (para a média)
 * @param ge Gestor a consultar
 * @param id Id do cliente
 * @return Soma das classificações, ou 0 se não houver avaliações
 */
int gestor_estatisticas_get_soma_aval_cliente(const GestorEstatisticas *ge, const char *id);


#endif
