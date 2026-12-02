#ifndef INDICE_COMPRAS_H
#define INDICE_COMPRAS_H

#include <stdbool.h>
#include <stdint.h>
#include "encomenda.h"

typedef struct indiceCompras IndiceCompras;

IndiceCompras *indice_compras_create(void);

void indice_compras_destroy(IndiceCompras *ic);

bool indice_compras_registrar(IndiceCompras *ic, const char *id_cliente, const char *id_produto, int64_t subtotal_cents, EstadoEncomenda estado);

void indice_compras_fechar(IndiceCompras *ic);

bool indice_compras_comprou(const IndiceCompras *ic, const char *id_cliente, const char *id_produto);

#endif