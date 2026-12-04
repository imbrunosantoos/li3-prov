#ifndef DADOS_H
#define DADOS_H
#include <stdbool.h>
#include "gestor_produtos.h"
#include "gestor_encomendas.h"
#include "gestor_clientes.h"
#include "gestor_vendedores.h"
#include "gestor_linhas_encomenda.h"
#include "gestor_estatisticas.h"
#include "indice_compras.h"

typedef struct dados Dados;

/**
 * @brief   Destrói a estrutura de dados e todos os gestores que ela contém
 * @param d A estrutura de dados a destruir
 */
void dados_destruir(Dados *d);

/**
 * @brief   Dá acesso ao gestor de produtos, só para leitura. É o getter que as queries devem usar.
 * @param d Estrutura de dados.
 * @return  O gestor de produtos. Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */
const GestorProdutos *dados_get_produtos(const Dados *d);

/**
 * @brief   Dá acesso ao gestor de clientes, só para leitura. É o getter que as queries devem usar.
 * @param d Estrutura de dados.
 * @return  O gestor de clientes. Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */
const GestorClientes *dados_get_clientes(const Dados *d);

/**
 * @brief   Dá acesso ao gestor de encomendas, só para leitura. É o getter que as queries devem usar.
 * @param d Estrutura de dados.
 * @return  O gestor de encomendas. Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */
const GestorEncomendas *dados_get_encomendas(const Dados *d);

/**
 * @brief   Dá acesso ao gestor de vendedores, só para leitura. É o getter que as queries devem usar.
 * @param d Estrutura de dados.
 * @return  O gestor de vendedores. Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */
const GestorVendedores *dados_get_vendedores(const Dados *d);

/**
 * @brief   Dá acesso ao gestor de linhas de encomenda, só para leitura. É o getter que as queries devem usar.
 * @param d Estrutura de dados.
 * @return  O gestor de linhas de encomenda. Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */
const GestorLinhaEncomenda *dados_get_linhasencomendas(const Dados *d);

/**
 * @brief   Dá acesso ao gestor de estatísticas, só para leitura. É o getter que as queries devem usar
 * @param d Estrutura de dados
 * @return  O gestor de estatísticas, pertence à estrutura de dados-não fazer free nem destroy
 */

const GestorEstatisticas *dados_get_estatisticas(const Dados *d);

/**
 * @brief   Dá acesso ao índice de compras, só para leitura. É o getter que as queries devem usar (por exemplo, a Q6).
 * @param d Estrutura de dados.
 * @return  O índice de compras, já fechado (páginas ordenadas e sem repetidos). Pertence à estrutura de dados: não fazer free nem destroy (é libertado pelo dados_destruir).
 */

const IndiceCompras *dados_get_indicecompras(const Dados *d);

 /**
 * @brief                   Função que cria e carrega os Dados.
 * @param pasta             Pasta onde estão os dados.
 * @param escrever_erros    True para escrever os resultados/<entidade>_errors.csv, false para não escrever nenhum ficheiro.
 * @return                  Devolve um Dados * ou um NULL se falhar.
 */

Dados *dados_carregar(const char *pasta, bool escrever_erros);

#endif
