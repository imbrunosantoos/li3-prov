#ifndef CARREGAMENTO_H
#define CARREGAMENTO_H

#include "gestor_clientes.h"
#include "gestor_vendedores.h"
#include "gestor_produtos.h"
#include "gestor_encomendas.h"
#include "gestor_linhas_encomenda.h"
#include "gestor_estatisticas.h"
#include "indice_compras.h"


/**
 * @brief Carrega os clientes de um CSV, as linhas inválidas vão para o ficheiro de erros
 * @param entrada Caminho do clientes.csv
 * @param erros   Caminho do ficheiro de erros a criar (com o cabeçalho original)
 * @param gc      Gestor onde inserir os clientes válidos
 * @return 0 se correu bem, -1 se não conseguiu abrir algum ficheiro
 */

int carregar_clientes(const char *entrada, const char *erros, GestorClientes *gc);

/**
 * @brief Carrega os vendedores de um CSV, as linhas inválidas vão para o ficheiro de erros
 * @param entrada Caminho do vendedores.csv
 * @param erros   Caminho do ficheiro de erros a criar (com o cabeçalho original)
 * @param gv      Gestor onde inserir os vendedores válidos
 * @return 0 se correu bem, -1 se não conseguiu abrir algum ficheiro
 */

int carregar_vendedores(const char *entrada, const char *erros, GestorVendedores *gv);

/**
 * @brief Carrega os produtos de um CSV, é inválido o produto cujo vendedor não existe
 * @param entrada Caminho do produtos.csv
 * @param erros   Caminho do ficheiro de erros a criar (com o cabeçalho original)
 * @param gp      Gestor onde inserir os produtos válidos
 * @param gv      Gestor de vendedores, só para consulta
 * @return 0 se correu bem, -1 se não conseguiu abrir algum ficheiro
 */

int carregar_produtos(const char *entrada, const char *erros, GestorProdutos *gp, GestorVendedores *gv);

/**
 * @brief Carrega as encomendas de um CSV, é inválida a encomenda cujo cliente não existe
 * @param entrada Caminho do encomendas.csv
 * @param erros   Caminho do ficheiro de erros a criar (com o cabeçalho original)
 * @param ge      Gestor onde inserir as encomendas válidas
 * @param gc      Gestor de clientes, só para consulta
 * @param gs      Gestor de estatísticas
 * @return 0 se correu bem, -1 se não conseguiu abrir algum ficheiro
 */

int carregar_encomendas(const char *entrada, const char *erros, GestorEncomendas *ge, GestorClientes *gc, GestorEstatisticas *gs);

/**
 * @brief Carrega as linhas de encomenda de um CSV
 * é inválida a linha cuja encomenda ou produto não existe, ou cujo par (encomenda, produto) já existe
 * @param entrada Caminho do linhas_encomenda.csv
 * @param erros   Caminho do ficheiro de erros a criar (com o cabeçalho original)
 * @param gl      Gestor onde inserir as linhas válidas
 * @param ge      Gestor de encomendas, só para consulta
 * @param gp      Gestor de produtos, só para consulta
 * @param gs      Gestor de estatísticas, atualizado a cada linha válida
 * @param ic   Índice de compras, onde cada linha válida regista quem comprou o quê 
 * @return 0 se correu bem, -1 se não conseguiu abrir algum ficheiro
 */


int carregar_linhas(const char *entrada, const char *erros, GestorLinhaEncomenda *gl, GestorEncomendas *ge, GestorProdutos *gp, GestorEstatisticas *gs, IndiceCompras *ic);


/**
 * @brief         Carrega as avaliações do CSV e soma-as aos contadores do produto e do cliente
 * @param entrada Caminho do avaliacoes.csv
 * @param erros   Caminho do ficheiro onde vão as linhas inválidas
 * @param gc      Gestor de clientes, já carregado
 * @param gp      Gestor de produtos, já carregado
 * @param gs      Gestor de estatísticas, onde se somam os contadores
 * @return        0 se correu bem, -1 se não conseguir abrir um dos ficheiros
 */
int carregar_avaliacoes(const char *entrada, const char *erros, GestorClientes *gc, GestorProdutos *gp, GestorEstatisticas *gs, const IndiceCompras *ic);

#endif
