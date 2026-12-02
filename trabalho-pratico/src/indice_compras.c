#include "indice_compras.h"

#include <stdlib.h>
#include <glib.h>
#include <string.h>

struct indiceCompras {
    GHashTable *por_cliente;
    GHashTable *por_produto;
};

IndiceCompras *indice_compras_create(void){
    IndiceCompras *ic = malloc (sizeof(IndiceCompras));
    if (ic == NULL) return NULL;

    ic->por_cliente = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)g_ptr_array_unref);
    ic->por_produto = g_hash_table_new_full(g_str_hash, g_str_equal, NULL, (GDestroyNotify)g_ptr_array_unref);

    return ic;
}

void indice_compras_destroy(IndiceCompras *ic){
    if (ic == NULL) return;

    g_hash_table_destroy(ic->por_cliente);

    g_hash_table_destroy(ic->por_produto);

    free(ic);
}
