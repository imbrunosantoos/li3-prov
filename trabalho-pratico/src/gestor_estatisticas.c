#include "gestor_estatisticas.h"

#include <glib.h>
#include <stdlib.h>
#include <string.h>

// estatísticas de um produto - privada, ninguém fora deste .c sabe que existe
typedef struct estatisticaProduto{
    int unidades;
    int64_t receita_cents;
    // avaliações do produto
    int n1;     // quantas avaliações de 1 estrela
    int n2;
    int n3;
    int n4;
    int n5;
    int soma;   // soma das classificações, para a média
}EstatisticaProduto;

typedef struct gastoCategoria{
    const char *categoria;
    int64_t total;
}GastoCategoria;

// estatísticas de um cliente - privada,
typedef struct estatisticaCliente
{
    int n;            // quantas avaliações o cliente fez
    int soma;         // soma das classificações que deu
    int nr_encomendas; // número de encomendas que o cliente fez sem contar as canceladas
    GArray *gastos;   // total de gastos do cliente por categoria
} EstatisticaCliente;


//uma posição do ranking-o produto e as unidades já calculadas
//assim a ordenação compara números em vez de ir procurar à tabela
typedef struct itemRanking{
    const Produto *p;
    int unidades;
}ItemRanking;

struct gestorEstatisticas{
    GHashTable *por_produto;
    GHashTable *por_cliente;
    ItemRanking *ranking;   // array ordenado- posição 0 = mais vendido
    int n_ranking;          // quantas posições tem
};

static void destruir_cliente(void *p){
    EstatisticaCliente *ec = p;

    if (ec == NULL) return;

    g_array_free(ec->gastos, TRUE);

    free(ec);
}

GestorEstatisticas *gestor_estatisticas_create(void){
    // calloc - os campos começam a NULL, para o destroy ser seguro mesmo antes de tudo estar criado
    GestorEstatisticas *ge = calloc(1,sizeof(GestorEstatisticas));
    if (ge == NULL)return NULL;

    // NULL - a chave aponta para o id do produto, que não é da tabela: quem o liberta é o produto    
    // free - cada estatística é criada com calloc no registrar_linha
    ge->por_produto = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, free);
    ge->por_cliente = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, destruir_cliente);

    return ge;
}

void gestor_estatisticas_destroy(GestorEstatisticas *ge){
    if(ge== NULL)return;
     // a tabela liberta cada chave e cada estatística com as funções dadas no create
    g_hash_table_destroy(ge->por_produto);
     g_hash_table_destroy(ge->por_cliente);
    // só o array, os produtos pertencem ao gestor de produtos
    free(ge->ranking);
    free(ge);   
}

bool gestor_estatisticas_registrar_linha(GestorEstatisticas *ge, const LinhaEncomenda *le, EstadoEncomenda estado){
    if(ge==NULL||le==NULL)return false;

    // encomenda cancelada não conta para as estatísticas, mas não é um erro
    if (estado == ENCOMENDA_CANCELADA)return true;

    // o id pertence a linha - aqui só é lido
    const char *id = linha_encomenda_get_id_produto(le);


    // procura as estatísticas deste produto (NULL se ainda não vendeu nada)
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id);

    if (ep == NULL){
        // primeira venda do produto - estatística nova
        ep = calloc(1, sizeof(EstatisticaProduto));
        if (ep == NULL)return false;

        g_hash_table_insert(ge->por_produto, (gpointer)(id), ep);
    }
    // o ep aponta para a estatística que está na tabela, por isso não é preciso voltar a inserir
    ep->receita_cents += linha_encomenda_subtotal_cents(le);

    ep->unidades += linha_encomenda_get_quantidade(le);

    return true;
}

int gestor_estatisticas_get_unidades(const GestorEstatisticas *ge, const char *id){
    if(ge == NULL || id == NULL)return 0;
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id);
    // produto sem vendas não tem entrada na tabela
    if (ep==NULL)return 0;
    return ep->unidades;
}

int64_t gestor_estatisticas_get_receita_cents(const GestorEstatisticas *ge, const char *id){
    if (ge == NULL || id == NULL)return 0;
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id);
    // produto sem vendas não tem entrada na tabela
    if(ep == NULL)return 0;
    return ep->receita_cents;
}

// o qsort chama esta função para saber qual de dois itens vem primeiro:
// negativo = a vem antes, positivo = b vem antes
//precisa do const void por causa do qsort
static int comparar_ranking(const void *a, const void *b){
    const ItemRanking *x = a;
    const ItemRanking *y = b;
    // mais unidades primeiro
    if (x->unidades > y->unidades)
        return -1;
    if (x->unidades < y->unidades)
        return 1;
    // empate: id menor primeiro
    return strcmp(produto_get_id(x->p), produto_get_id(y->p));
}

bool gestor_estatisticas_construir_ranking(GestorEstatisticas *ge, const GestorProdutos *gp){
    if (ge == NULL || gp == NULL) return false;

    int n;
    const Produto **lista = gestor_produtos_lista(gp, &n);
    if (lista == NULL) return false;

    ItemRanking *ranking = malloc(n * sizeof(ItemRanking));
    if (ranking == NULL){
        free(lista);
        return false;
    }

    // junta a cada produto as suas unidades (0 se nunca vendeu)
    for (int i = 0; i < n; i++){
        ranking[i].p = lista[i];
        ranking[i].unidades = gestor_estatisticas_get_unidades(ge, produto_get_id(lista[i]));
    }
    // a lista já não é precisa pq  os apontadores passaram para o ranking
    free(lista);

    // ordena uma única vez- a partir daqui a Q2 só lê
    qsort(ranking, n, sizeof(ItemRanking), comparar_ranking);

    ge->ranking = ranking;
    ge->n_ranking = n;
    return true;
}

int gestor_estatisticas_ranking_num(const GestorEstatisticas *ge){
    if (ge == NULL) return 0;
    return ge->n_ranking;
}

const Produto *gestor_estatisticas_ranking_get(const GestorEstatisticas *ge, int i){
    if (ge == NULL || i < 0 || i >= ge->n_ranking) return NULL;
    return ge->ranking[i].p;
}

static EstatisticaCliente *criar_cliente(GestorEstatisticas *ge, const char *id_cliente)
{
    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id_cliente);
    if (ec == NULL) 
    {
        ec = calloc(1, sizeof(EstatisticaCliente));
        if (ec == NULL)
            return NULL;
        ec->gastos = g_array_new(FALSE, FALSE, sizeof(GastoCategoria));
        g_hash_table_insert(ge->por_cliente, (gpointer)id_cliente, ec);
    }

    return ec;
}

bool gestor_estatisticas_registrar_encomenda(GestorEstatisticas *ge, const char *id_cliente, EstadoEncomenda estado)
{
    if (ge == NULL || id_cliente == NULL)
        return false;
    
    if (estado == ENCOMENDA_CANCELADA)
        return true;
    
    EstatisticaCliente *ec = criar_cliente(ge, id_cliente);

    if (ec == NULL)
        return false;
    
    ec->nr_encomendas++;
    
    return true;
}

bool gestor_estatisticas_registrar_gasto(GestorEstatisticas *ge, const char *id_cliente, const char *categoria, int64_t cents, EstadoEncomenda estado){
    if (ge == NULL || id_cliente == NULL || categoria == NULL)
        return false;

    if (estado == ENCOMENDA_CANCELADA)
        return true;

    EstatisticaCliente *ec = criar_cliente(ge, id_cliente);

    if (ec == NULL)
        return false;

    for(guint i = 0; i < ec->gastos->len; i++){
        GastoCategoria *g = &g_array_index(ec->gastos, GastoCategoria, i);
        if (!strcmp(g->categoria, categoria))
        {
            g->total += cents;
            return true;
        }
    }

    GastoCategoria novo;
    novo.categoria = categoria;
    novo.total = cents;

    g_array_append_val(ec->gastos, novo);

    return true;
}

// soma uma avaliação válida aos contadores do produto e do cliente
bool gestor_estatisticas_registrar_avaliacao(GestorEstatisticas *ge, const char *id_cliente, const char *id_produto, int classificacao)
{
    if (ge == NULL || id_cliente == NULL || id_produto == NULL)
        return false;

    // ---- produto ----
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id_produto);
    if (ep == NULL)
    {
        // primeira vez que aparece: cria os contadores todos a zero
        ep = calloc(1, sizeof(EstatisticaProduto));
        if (ep == NULL)
            return false;
        g_hash_table_insert(ge->por_produto, (gpointer)id_produto, ep);
    }

    if (classificacao == 1)
        ep->n1++;
    else if (classificacao == 2)
        ep->n2++;
    else if (classificacao == 3)
        ep->n3++;
    else if (classificacao == 4)
        ep->n4++;
    else if (classificacao == 5)
        ep->n5++;
    else
        return false; // nunca devia acontecer, a classificação já foi validada

    ep->soma += classificacao;

    // ---- cliente ----
    EstatisticaCliente *ec = criar_cliente(ge, id_cliente);

    if (ec == NULL)
        return false;

    ec->n++;
    ec->soma += classificacao;

    return true;
}

int gestor_estatisticas_get_n_encomendas(const GestorEstatisticas *ge , const char *id)
{
    if (ge == NULL || id == NULL) return 0;

    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id);

    if (ec == NULL) return 0;

    return ec->nr_encomendas;
}

int64_t gestor_estatisticas_get_gasto_cents(const GestorEstatisticas *ge, const char *id)
{
    if (ge == NULL || id == NULL) return 0;

    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id);

    if (ec == NULL) return 0;

    int64_t sum = 0;

    for(guint i = 0; i < ec->gastos->len; i++){
        GastoCategoria *g = &g_array_index(ec->gastos, GastoCategoria, i);

        sum += g->total;
    }

    return sum;
}

const char *gestor_estatisticas_get_categoria_favorita(const GestorEstatisticas *ge, const char *id)
{
    if (ge == NULL || id == NULL) return "";

    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id);

    if (ec == NULL) return "";

    GastoCategoria *melhor = NULL;

    for(guint i = 0; i < ec->gastos->len; i++)
    {
        GastoCategoria *g = &g_array_index(ec->gastos, GastoCategoria, i);

        if(melhor == NULL || g->total > melhor->total || (g->total == melhor->total && strcmp(g->categoria, melhor->categoria) < 0))
            melhor = g;
    }

    if (melhor == NULL) return "";

    return melhor -> categoria;
}

// getters para a Q4 e a Q5 lerem os contadores
int gestor_estatisticas_get_n_aval_produto(const GestorEstatisticas *ge, const char *id, int estrelas){
    if (ge == NULL || id == NULL) return 0;
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id);
    // produto sem vendas nem avaliações não tem entrada na tabela
    if (ep == NULL) return 0;
    if (estrelas == 1) return ep->n1;
    if (estrelas == 2) return ep->n2;
    if (estrelas == 3) return ep->n3;
    if (estrelas == 4) return ep->n4;
    if (estrelas == 5) return ep->n5;
    return 0;
}

int gestor_estatisticas_get_soma_aval_produto(const GestorEstatisticas *ge, const char *id){
    if (ge == NULL || id == NULL) return 0;
    EstatisticaProduto *ep = g_hash_table_lookup(ge->por_produto, id);
    if (ep == NULL) return 0;
    return ep->soma;
}

int gestor_estatisticas_get_n_aval_cliente(const GestorEstatisticas *ge, const char *id){
    if (ge == NULL || id == NULL) return 0;
    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id);
    // cliente sem avaliações não tem entrada na tabela
    if (ec == NULL) return 0;
    return ec->n;
}

int gestor_estatisticas_get_soma_aval_cliente(const GestorEstatisticas *ge, const char *id){
    if (ge == NULL || id == NULL) return 0;
    EstatisticaCliente *ec = g_hash_table_lookup(ge->por_cliente, id);
    if (ec == NULL) return 0;
    return ec->soma;
}
