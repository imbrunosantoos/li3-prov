#include "dados.h"
#include "carregamento.h"
#include <stdio.h>
#include <stdlib.h>

struct dados
{
    GestorProdutos *produtos;
    GestorClientes *clientes;
    GestorVendedores *vendedores;
    GestorEncomendas *encomendas;
    GestorLinhaEncomenda *linhasencomendas;
    GestorEstatisticas *estatisticas;
    IndiceCompras *indicecompras;
};

void dados_destruir(Dados *d)
{
    if (d != NULL)
    {
        // o índice sai primeiro: as páginas apontam para ids que vivem nas encomendas e nos produtos
        indice_compras_destroy(d->indicecompras);
        gestor_estatisticas_destroy(d->estatisticas);
        gestor_linha_encomenda_destroy(d->linhasencomendas);
        gestor_encomendas_destroy(d->encomendas);
        gestor_produtos_destroy(d->produtos);
        gestor_vendedores_destroy(d->vendedores);
        gestor_clientes_destroy(d->clientes);

        free(d);
    }
}

static Dados *dados_criar(void)
{
    Dados *d = calloc(1, sizeof(Dados));
    if (d == NULL)
        return NULL;

    d->produtos = gestor_produtos_create();
    if (d->produtos == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->clientes = gestor_clientes_create();
    if (d->clientes == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->vendedores = gestor_vendedores_create();
    if (d->vendedores == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->encomendas = gestor_encomendas_create();
    if (d->encomendas == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->linhasencomendas = gestor_linha_encomenda_create();
    if (d->linhasencomendas == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->estatisticas = gestor_estatisticas_create();
    if (d->estatisticas == NULL)
    {
        dados_destruir(d);
        return NULL;
    }

    d->indicecompras = indice_compras_create();
    if (d->indicecompras == NULL)
    {
        dados_destruir(d);
        return NULL;
    }
    return d;
}

const GestorProdutos *dados_get_produtos(const Dados *d)
{
    return d->produtos;
}

const GestorClientes *dados_get_clientes(const Dados *d)
{
    return d->clientes;
}

const GestorVendedores *dados_get_vendedores(const Dados *d)
{
    return d->vendedores;
}

const GestorEncomendas *dados_get_encomendas(const Dados *d)
{
    return d->encomendas;
}

const GestorLinhaEncomenda *dados_get_linhasencomendas(const Dados *d)
{
    return d->linhasencomendas;
}

const GestorEstatisticas *dados_get_estatisticas(const Dados *d)
{
    return d->estatisticas;
}

const IndiceCompras *dados_get_indicecompras(const Dados *d)
{
    return d->indicecompras;
}

/**
 * @brief Escreve em caminho o texto "pasta/nome" seguido de fim.
 * @param pasta        Pasta onde está (ou vai ficar) o ficheiro.
 * @param nome         Nome do ficheiro sem extensão (ex.: "clientes").
 * @param caminho      Buffer onde o caminho é escrito.
 * @param tam_caminho  Tamanho do buffer caminho, em bytes.
 * @param fim          Terminação a acrescentar (ex.: ".csv").
 */
static void escreve_caminho(const char *pasta, const char *nome, char *caminho, size_t tam_caminho, const char *fim)
{
    snprintf(caminho, tam_caminho, "%s/%s%s", pasta, nome, fim);
}

/**
 * @brief Escreve os caminhos de entrada e de erros de uma entidade.
 *
 * Entrada: "pasta/nome.csv". Erros: "resultados/nome_errors.csv".
 *
 * @param pasta    Pasta do dataset.
 * @param nome     Nome da entidade (ex.: "vendedores").
 * @param entrada  Buffer onde é escrito o caminho do ficheiro de entrada.
 * @param saida    Buffer onde é escrito o caminho do ficheiro de erros.
 * @param tam      Tamanho de cada um dos dois buffers, em bytes.
 */
static void escreve_caminhos(const char *pasta, const char *nome, char *entrada, char *saida, size_t tam)
{
    escreve_caminho(pasta, nome, entrada, tam, ".csv");
    escreve_caminho("resultados", nome, saida, tam, "_errors.csv");
}

/**
 * @brief    Usada quando uma carga falha: destrói os dados e devolve NULL
 * @param d  Dados a serem apagados.
 * @return   Devolve NULL.
 */
static Dados *carga_falha(Dados *d)
{
    dados_destruir(d);
    return NULL;
}

Dados *dados_carregar(const char *pasta, bool escrever_erros)
{
    Dados *d = dados_criar();

    if (d == NULL)
    {
        fprintf(stderr, "Erro: sem memoria para criar os dados\n");
        return NULL;
    }

    char caminho_entrada[512];
    char caminho_saida[512];

    const char *erros = (escrever_erros) ? caminho_saida : NULL;

    escreve_caminhos(pasta, "vendedores", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_vendedores(caminho_entrada, erros, d->vendedores) < 0)
        return carga_falha(d);

    escreve_caminhos(pasta, "clientes", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_clientes(caminho_entrada, erros, d->clientes) < 0)
        return carga_falha(d);

    escreve_caminhos(pasta, "produtos", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_produtos(caminho_entrada, erros, d->produtos, d->vendedores) < 0)
        return carga_falha(d);

    escreve_caminhos(pasta, "encomendas", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_encomendas(caminho_entrada, erros, d->encomendas, d->clientes, d->estatisticas) < 0)
        return carga_falha(d);

    escreve_caminhos(pasta, "linhas_encomenda", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_linhas(caminho_entrada, erros, d->linhasencomendas, d->encomendas, d->produtos, d->estatisticas, d->indicecompras) < 0)
        return carga_falha(d);

    // fecha o índice logo depois das linhas: ordena as páginas e tira os repetidos,só a partir daqui o comprou responde certo
    indice_compras_fechar(d->indicecompras);
    
     // as avaliações vêm depois do índice fechado, porque cada uma pergunta se o cliente comprou o produto
    escreve_caminhos(pasta, "avaliacoes", caminho_entrada, caminho_saida, sizeof(caminho_entrada));

    if (carregar_avaliacoes(caminho_entrada, erros, d->clientes, d->produtos, d->estatisticas, d->indicecompras) < 0)
        return carga_falha(d);

    gestor_estatisticas_construir_ranking(d->estatisticas, d->produtos);

    return d;
}
