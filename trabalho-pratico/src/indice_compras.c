#include "indice_compras.h"

#include <stdlib.h>
#include <glib.h>
#include <string.h>

// os dois "cadernos" do índice:
// por_cliente: id do cliente -> página com os ids dos produtos que ele comprou
// por_produto: id do produto -> página com os ids dos clientes que o compraram
struct indiceCompras{
    GHashTable *por_cliente;
    GHashTable *por_produto;
};

IndiceCompras *indice_compras_create(void){
    IndiceCompras *ic = malloc (sizeof(IndiceCompras));
    if (ic == NULL) return NULL;
    // as chaves são os ids que já existem nos gestores de clientes e de produtos,
    // por isso a tabela não as liberta (NULL); só liberta as páginas (g_ptr_array_unref)
    ic->por_cliente = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)g_ptr_array_unref);
    ic->por_produto = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)g_ptr_array_unref);

    return ic;
}

void indice_compras_destroy(IndiceCompras *ic){
    // destruir as tabelas liberta as páginas, mas não os ids lá dentro: esses são dos gestores
    if (ic == NULL) return;

    g_hash_table_destroy(ic->por_cliente);

    g_hash_table_destroy(ic->por_produto);

    free(ic);
}

bool indice_compras_registrar(IndiceCompras *ic, const char *id_cliente, const char *id_produto, EstadoEncomenda estado){
    if (ic == NULL || id_produto == NULL || id_cliente == NULL) return false;

    // as encomendas canceladas não contam como compra, mas isso não é um erro
    if (estado == ENCOMENDA_CANCELADA) return true;

    // caderno B- na página do produto fica quem o comprou (o cliente)
    GPtrArray *pagina_produto = g_hash_table_lookup(ic->por_produto, id_produto);

    if (pagina_produto == NULL){
        // página sem função de libertar-os ids lá dentro são dos gestores, não do índice
        pagina_produto = g_ptr_array_new();
        g_hash_table_insert (ic->por_produto, (gpointer)id_produto, pagina_produto);
    }
    g_ptr_array_add(pagina_produto, (gpointer)id_cliente);
            
    GPtrArray *pagina_cliente = g_hash_table_lookup(ic->por_cliente, id_cliente);

    // caderno A: na página do cliente fica o que ele comprou (o produto)
    if (pagina_cliente == NULL){
        pagina_cliente = g_ptr_array_new();
        g_hash_table_insert (ic->por_cliente, (gpointer)id_cliente, pagina_cliente);
    }
    g_ptr_array_add(pagina_cliente, (gpointer)id_produto);

    // os repetidos (o mesmo par em várias encomendas) ficam por agora, o fechar tira-os
    return true;
}

static gint compara_ids(gconstpointer a, gconstpointer b){
    // diz ao sort qual de dois ids vem primeiro-o sort_values passa os próprios ids
    return strcmp (a, b);
}

// arruma uma página: ordena-a e tira os repetidos, o foreach chama-a para cada página
static void fechar_pagina(gpointer chave, gpointer valor, gpointer extra){
    (void)chave;
    (void)extra;

    GPtrArray *pagina = valor;
    if(pagina->len == 0)return;

    g_ptr_array_sort_values (pagina, compara_ids);

    guint m = 1;

    for(guint i = 1; i < pagina->len; i++){
        gpointer atual = g_ptr_array_index(pagina, i);
        gpointer ultimo = g_ptr_array_index(pagina, m - 1);
        
        if (strcmp(atual, ultimo) != 0){
            pagina->pdata[m] = atual;
            m++;
        }
    }
    // as primeiras m posições têm a página limpa, o que sobra no fim é lixo e é cortado
    g_ptr_array_set_size(pagina, m);

}
void indice_compras_fechar(IndiceCompras *ic){
    if(ic == NULL)return;

    // o foreach chama o fechar_pagina para cada página dos dois cadernos
    g_hash_table_foreach(ic->por_cliente, fechar_pagina, NULL);
    g_hash_table_foreach(ic->por_produto, fechar_pagina, NULL);
}


bool indice_compras_comprou(const IndiceCompras *ic, const char *id_cliente, const char *id_produto){
    if (ic == NULL || id_cliente == NULL || id_produto == NULL) return false;

    // a página do cliente tem os produtos que ele comprou, já ordenados pelo fechar
    GPtrArray *pagina = g_hash_table_lookup(ic->por_cliente, id_cliente);
    // sem página- o cliente nunca comprou nada
    if (pagina == NULL) return false;

    guint inicio = 0;
    guint fim = pagina->len;
    // pesquisa binária
    while(inicio < fim){
        guint meio = inicio + (fim - inicio)/2;
        int r = strcmp (g_ptr_array_index(pagina, meio), id_produto);

        if (r == 0) return true;


        // o do meio vem antes do procurado, por isso só pode estar a direita
        else if (r < 0) {
            inicio = meio + 1;
        }
        //só pode estar à esquerda (fim = meio e não meio - 1(guint n pode ser negativo)
        else fim = meio;
    }
    return false;
}

// faz o trabalho das duas funções públicas-lê a página da chave no caderno e chama a funcao para cada id, sempre com o mesmo extra
static void percorrer_pagina(GHashTable *caderno, const char *id, VisitarId funcao, void *extra){
    if (caderno == NULL || id == NULL || funcao == NULL) return;

    GPtrArray *pagina = g_hash_table_lookup(caderno, id);

    if (pagina == NULL) return;

    // a página nunca sai do índice- quem chamou só recebe os ids, um de cada vez
    for(guint i = 0; i < pagina->len; i++) {
        funcao(g_ptr_array_index(pagina, i), extra);
    }
}

void indice_compras_para_cada_comprador(const IndiceCompras *ic, const char *id_produto, VisitarId funcao, void *extra){
    // o ic tem de ser verificado aqui, porque a percorrer_pagina já só recebe o caderno
    if (ic == NULL) return;

    percorrer_pagina(ic->por_produto, id_produto, funcao, extra);
}

void indice_compras_para_cada_produto_comprado(const IndiceCompras *ic, const char *id_cliente, VisitarId funcao, void *extra){
    if (ic == NULL) return;

    percorrer_pagina (ic->por_cliente, id_cliente, funcao, extra);
}
