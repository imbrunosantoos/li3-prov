#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <glib.h> 

#include "queries.h"
#include "utils.h"

static const char *estado_para_texto(EstadoEncomenda estado)
{
    switch (estado)
    {
    case ENCOMENDA_PAGA:
        return "paga";
    case ENCOMENDA_CANCELADA:
        return "cancelada";
    case ENCOMENDA_ENVIADA:
        return "enviada";
    case ENCOMENDA_ENTREGUE:
        return "entregue";
    }
    return "";
}

static int comparar_linhas_por_produto(const void *a, const void *b)
{
    const LinhaEncomenda *la = *(const LinhaEncomenda *const *)a;
    const LinhaEncomenda *lb = *(const LinhaEncomenda *const *)b;
    return strcmp(linha_encomenda_get_id_produto(la), linha_encomenda_get_id_produto(lb));
}

//devolve o estado do produto em texto
static const char *estado_produto_para_texto(EstadoProduto estado){
    if (estado == PRODUTO_ATIVO){
        return "ativo";
    }
    return "descontinuado";
}
//escreve euros no output
static void escrever_euros(Output *o, int64_t cents)
{
    char txt[32];
    utils_cents_para_string_em_euros(cents, txt, sizeof(txt));
    output_campo(o, txt);
}

//escreve o valor inteiro no output
static void escrever_inteiro(Output *o, int valor)
{
    char txt[16];
    snprintf(txt, sizeof(txt), "%d", valor);
    output_campo(o, txt);
}

static void escrever_media(Output *o, int soma, int n)
{
    double media = 0.0;

    if(n > 0)
        media = (double)soma/n;
    
    char txt[16];
    snprintf(txt, sizeof(txt), "%.3f", media);

    output_campo(o,txt);
}

//escreve a ficha de um produto, (unidade e a receita ja vem calculada do gestor de estatisticas)
void query1(const Dados *d, Output *o, char *const *args, int n_args)
{
    const Produto *p = NULL;
    if (n_args >= 1)
        p = gestor_produtos_procurar(dados_get_produtos(d), args[0]);

    if (p == NULL)
    {
        output_fim_linha(o);
        return;
    }

    const char *id = args[0];

    const Vendedor *v = gestor_vendedores_procurar(dados_get_vendedores(d), produto_get_id_vendedor(p));
    const char *nome_vendedor = "";
    if (v != NULL)
        nome_vendedor = get_vendedor_nome(v);

    const GestorEstatisticas *ge = dados_get_estatisticas(d);

    output_campo(o, produto_get_nome(p));
    output_campo(o, produto_get_categoria(p));
    escrever_euros(o, produto_get_preco_atual_cents(p));
    output_campo(o, estado_produto_para_texto(produto_get_estado_produto(p)));
    output_campo(o, nome_vendedor);
    escrever_inteiro(o, gestor_estatisticas_get_unidades(ge, id));
    escrever_euros(o, gestor_estatisticas_get_receita_cents(ge, id));
    output_fim_linha(o);
}

// sem filtro-todos os produtos servem, com filtro-só os dessa categoria
static bool pertence_categoria(const Produto *p, const char *categoria)
{
    if (categoria == NULL)
        return true;
    return strcmp(produto_get_categoria(p), categoria) == 0;
}

//top N produtos mais vendidos (opcionalmente só de uma categoria), lidos do ranking já ordenado na carga
void query2(const Dados *d, Output *o, char *const *args, int n_args)
{
    if (n_args < 1)
    {
        output_fim_linha(o);
        return;
    }

    int n = atoi(args[0]);

    // a categoria é opcional: sem ela entram todos os produtos
    const char *categoria = NULL;
    if (n_args >= 2)
        categoria = args[1];

    const GestorEstatisticas *ge = dados_get_estatisticas(d);
    int total = gestor_estatisticas_ranking_num(ge);
    int escritos = 0;

    //para quando acaba o ranking ou quando já escreveu n produtos
    for (int i = 0; i < total && escritos < n; i++)
    {
        const Produto *p = gestor_estatisticas_ranking_get(ge, i);

        // a ordem dentro de uma categoria é a mesma do ranking, por isso basta saltar as outras
        if (!pertence_categoria(p, categoria))
            continue;

        const char *id = produto_get_id(p);

        output_campo(o, produto_get_nome(p));
        output_campo(o, produto_get_categoria(p));
        escrever_inteiro(o, gestor_estatisticas_get_unidades(ge, id));
        escrever_euros(o, gestor_estatisticas_get_receita_cents(ge, id));
        output_fim_linha(o);
        escritos++;
    }

    // nenhum produto satisfez o pedido-linha vazia
    if (escritos == 0)
        output_fim_linha(o);
}

void query3(const Dados *d, Output *o, char *const *args, int n_args)
{
    if (n_args < 1)
    {
        output_fim_linha(o);
        return;
    }

    const char *id_encomenda = args[0];

    const Encomenda *e = gestor_encomendas_procurar(dados_get_encomendas(d), id_encomenda);

    if (e == NULL)
    {
        output_fim_linha(o);
        return;
    }

    const Cliente *c = gestor_clientes_procurar(dados_get_clientes(d), encomenda_get_id_cliente(e));

    if (c == NULL)
    {
        output_fim_linha(o);
        return;
    }

    const char *nome_cliente = get_cliente_nome(c);

    int n = gestor_linha_encomenda_num_linhas(dados_get_linhasencomendas(d), id_encomenda);
    int64_t total = 0;

    const LinhaEncomenda **linhas = malloc(n * sizeof(const LinhaEncomenda *));

    for (int i = 0; i < n; i++)
    {
        const LinhaEncomenda *l = gestor_linha_encomenda_get_linha(dados_get_linhasencomendas(d), id_encomenda, i);
        total += linha_encomenda_subtotal_cents(l);
        linhas[i] = l;
    }

    qsort(linhas, n, sizeof(const LinhaEncomenda *), comparar_linhas_por_produto);

    char total_txt[32];
    utils_cents_para_string_em_euros(total, total_txt, sizeof(total_txt));

    const char *data = encomenda_get_data(e);

    const char *estado_e = estado_para_texto(encomenda_get_estado_encomenda(e));

    output_campo(o, nome_cliente);
    output_campo(o, data);
    output_campo(o, estado_e);
    output_campo(o, total_txt);
    output_fim_linha(o);

    for (int i = 0; i < n; i++)
    {
        const LinhaEncomenda *l = linhas[i];
        const char *id_produto = linha_encomenda_get_id_produto(l);

        const Produto *p = gestor_produtos_procurar(dados_get_produtos(d), id_produto);
        const char *nome_produto = (p != NULL) ? produto_get_nome(p) : "";

        char qtd_txt[16];
        snprintf(qtd_txt, sizeof(qtd_txt), "%d", linha_encomenda_get_quantidade(l));

        char preco_txt[32];
        utils_cents_para_string_em_euros(linha_encomenda_get_preco_unitario_cents(l), preco_txt, sizeof(preco_txt));

        char subtotal_txt[32];
        utils_cents_para_string_em_euros(linha_encomenda_subtotal_cents(l), subtotal_txt, sizeof(subtotal_txt));

        output_campo(o, id_produto);
        output_campo(o, nome_produto);
        output_campo(o, qtd_txt);
        output_campo(o, preco_txt);
        output_campo(o, subtotal_txt);
        output_fim_linha(o);
    }

    free(linhas);
}


// resumo das avaliações de um produto (os contadores já vêm calculados do gestor de estatísticas)
void query4(const Dados *d, Output *o, char *const *args, int n_args)
{
    if (n_args < 1)
    {
        output_fim_linha(o);
        return;
    }

    // produto inexistente: linha vazia
    if (gestor_produtos_procurar(dados_get_produtos(d), args[0]) == NULL)
    {
        output_fim_linha(o);
        return;
    }

    const GestorEstatisticas *ge = dados_get_estatisticas(d);

    const char *id = args[0];

    // quantas avaliações de cada número de estrelas
    int n1 = gestor_estatisticas_get_n_aval_produto(ge, id, 1);
    int n2 = gestor_estatisticas_get_n_aval_produto(ge, id, 2);
    int n3 = gestor_estatisticas_get_n_aval_produto(ge, id, 3);
    int n4 = gestor_estatisticas_get_n_aval_produto(ge, id, 4);
    int n5 = gestor_estatisticas_get_n_aval_produto(ge, id, 5);

    // o número de avaliações é a soma dos cinco contadores
    int total = n1 + n2 + n3 + n4 + n5;

    // sem avaliações, o escrever_media escreve 0.000
    escrever_media(o, gestor_estatisticas_get_soma_aval_produto(ge, id), total);
    escrever_inteiro(o, total);
    escrever_inteiro(o, n1);
    escrever_inteiro(o, n2);
    escrever_inteiro(o, n3);
    escrever_inteiro(o, n4);
    escrever_inteiro(o, n5);
    output_fim_linha(o);
}


// ---------- Q5
void query5(const Dados *d, Output *o, char *const *args, int n_args){
    if (n_args < 1)
    {
        output_fim_linha(o);
        return;
    }

    if(gestor_clientes_procurar(dados_get_clientes(d),args[0])== NULL)
    {
        output_fim_linha(o);
        return;
    }

    const GestorEstatisticas *ge = dados_get_estatisticas(d);

    const char *id_cliente = args[0];
    
    escrever_euros(o,gestor_estatisticas_get_gasto_cents(ge,id_cliente));
    
    escrever_inteiro(o,gestor_estatisticas_get_n_encomendas(ge,id_cliente));

    output_campo(o, gestor_estatisticas_get_categoria_favorita(ge,id_cliente));

    escrever_inteiro(o,gestor_estatisticas_get_n_aval_cliente(ge,id_cliente));

    escrever_media(o, gestor_estatisticas_get_soma_aval_cliente(ge, id_cliente),gestor_estatisticas_get_n_aval_cliente(ge, id_cliente));

    output_fim_linha(o);
}



// ---------- Q6

// o número de compradores em comum de um produto com o X
typedef struct {
    const char *id_produto;
    int n_compradores;
} Contagem;

// o que a Q6 vai anotando enquanto percorre o índice (é o extra das duas funções)
typedef struct {
    const IndiceCompras *ic;
    const char *id_x;
    GHashTable *fichas; 
    GPtrArray *lista; // array que vai crescendo sozinho(não precisa saber o tamanho à partida)
} CtxQ6;

// chamada para cada produto que um comprador de X comprou- soma 1 na ficha desse produto
static void q6_somar_produto(const char *id_produto, void *extra){
    CtxQ6 *c = extra;

    // o índice entrega o id do próprio produto, por isso o X chega sempre com o mesmo endereço
    if (id_produto == c->id_x) return;

    Contagem *ficha = g_hash_table_lookup(c->fichas, id_produto);

    // primeira vez que o produto aparece-ficha nova, na lista (para ordenar) e na tabela (para a achar)
    if (ficha == NULL) {
        ficha = malloc(sizeof(Contagem));
        if (ficha == NULL) return;

        ficha->id_produto = id_produto;
        ficha->n_compradores = 1;

        g_ptr_array_add(c->lista, ficha);

        g_hash_table_insert(c->fichas, (gpointer)id_produto, ficha);
    }

    else {
        ficha->n_compradores++;
    }

}

// chamada para cada comprador de X: percorre os produtos que ele comprou
static void q6_percorrer_comprador(const char *id_cliente, void *extra){
    CtxQ6 *c = extra;

    indice_compras_para_cada_produto_comprado(c->ic, id_cliente, q6_somar_produto, c);
}

// mais compradores em comum primeiro, e em empate, o id mais pequeno
static gint comparar_fichas(gconstpointer a, gconstpointer b){
    const Contagem *x = a;
    const Contagem *y = b;
    
    if (x->n_compradores != y->n_compradores){
        return y->n_compradores - x->n_compradores;
    }
    
    return strcmp(x->id_produto, y->id_produto); 
}

// para cada comprador de X, soma 1 a cada outro produto que ele comprou-depois escreve os N com mais pontos
void query6(const Dados *d, Output *o, char *const *args, int n_args){
    if (n_args < 2){
        output_fim_linha(o);
        return;
    }

    const GestorProdutos *gp = dados_get_produtos(d);

    const Produto *x = gestor_produtos_procurar(gp, args[0]);
    int n = atoi(args[1]);

    if(x == NULL || n <= 0){
        output_fim_linha(o);
        return;
    }

    CtxQ6 c;

    c.ic = dados_get_indicecompras(d);

    // o id do próprio produto, não o args[0]- é este endereço que o índice entrega
    c.id_x = produto_get_id(x);
    
    c.fichas = g_hash_table_new(g_direct_hash, g_direct_equal); // funcoes que fazem a tabela comparar enderecos

    c.lista = g_ptr_array_new_with_free_func(free); // a lista é dona das fichas(qnd libertar faz free a cada uma)

    indice_compras_para_cada_comprador(c.ic, c.id_x, q6_percorrer_comprador, &c);

    // X sem compradores, ou eles só compraram o X-linha vazia, sem return pq libertamos tudo no fim
    if (c.lista->len == 0){
        output_fim_linha(o);
    }

    g_ptr_array_sort_values(c.lista, comparar_fichas);

    for(guint i = 0; i < c.lista->len && i < (guint)n; i++){
        const Contagem *ficha = g_ptr_array_index(c.lista, i);
        output_campo(o, ficha->id_produto);

        output_campo(o, produto_get_nome(gestor_produtos_procurar(gp, ficha->id_produto)));

        escrever_inteiro(o, ficha->n_compradores);

        output_fim_linha(o);
    }

    // a tabela só aponta para as fichas, quem as liberta é a lista
    g_hash_table_destroy(c.fichas);
    g_ptr_array_free(c.lista, TRUE);
}
