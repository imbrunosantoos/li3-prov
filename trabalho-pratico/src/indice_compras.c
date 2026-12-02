#include "indice_compras.h"

#include <stdlib.h>
#include <glib.h>
#include <string.h>

// os dois "cadernos" do índice:
// por_cliente: id do cliente -> página com os ids dos produtos que ele comprou
// por_produto: id do produto -> página com os ids dos clientes que o compraramstruct indiceCompras {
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


