#include "carregamento.h"
#include "parser.h"
#include "validadores.h"
#include "cliente.h"
#include "vendedor.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "produto.h"
#include "gestor_produtos.h"
#include "encomenda.h"
#include "gestor_encomendas.h"
#include "gestor_linhas_encomenda.h"
#include <stdlib.h>
#include "indice_compras.h"

// número máximo de campos numa linha do CSV 
#define MAX_CAMPOS 10

// função que trata uma linha já separada em campos
// devolve true se a linha foi aceite e guardada, false se vai para os erros
// o ctx é um void * porque cada ficheiro precisa de gestores diferentes
typedef bool (*ProcessarLinha)(char **campos, int n, void *ctx);
 
 
// o ciclo é igual para todos os ficheiros, só muda o que se faz com cada linha
// por isso essa parte vem de fora, na função processar
static int carregar_ficheiro (const char *entrada, const char *erros, ProcessarLinha processar, void *ctx) {
    FILE *f_in = fopen (entrada, "r");
    if (!f_in) {
        perror("ERRO AO ABRIR FICHEIRO DE ENTRADA");
        return -1;
    }
    FILE *f_er = NULL;
    if (erros != NULL){
        f_er = fopen (erros, "w");
        if (!f_er) {
            perror("ERRO AO ABRIR FICHEIRO DE ERROS");
            fclose(f_in);
            return -1;
        }
    }
    char *buffer = NULL;
    size_t tam = 0;
    char *campos [MAX_CAMPOS];
    if (getline(&buffer, &tam, f_in) != -1 && (f_er != NULL))
        fputs (buffer, f_er);
    while (getline(&buffer, &tam, f_in) != -1) {
        char *linha_copia = strdup(buffer);
        if (!linha_copia) break;
        linha_copia[strcspn (linha_copia, "\r\n")] = '\0';
        int n = separar_campos(linha_copia, campos, MAX_CAMPOS, ";");
        if (!processar(campos, n, ctx) && (f_er != NULL))
            fputs(buffer, f_er);
        free(linha_copia);
    }
    free(buffer);
    fclose (f_in);
    if (f_er != NULL)
        fclose (f_er);
    return 0;
}


// o void * só leva um ponteiro, por isso quando são precisos vários gestores
// junta-se tudo numa struct e passa-se o endereço dela
typedef struct {
    GestorProdutos *gp;
    GestorVendedores *gv;
} CtxProdutos;
 
typedef struct {
    GestorEncomendas *ge;
    GestorClientes *gc;
    GestorEstatisticas *gs;
} CtxEncomendas;
 
typedef struct {
    GestorLinhaEncomenda *gl;
    GestorEncomendas *ge;
    GestorProdutos *gp;
    GestorEstatisticas *gs;
    IndiceCompras *ic;
} CtxLinhas;
 
 
// clientes só precisam do seu gestor, por isso o ctx é o próprio gestor
static bool processar_cliente (char **campos, int n, void *ctx) {
    GestorClientes *gc = (GestorClientes *) ctx;
    if (!validar_linha_cliente((const char **)campos, n))
        return false;
    Cliente *c = cliente_novo(campos[0], campos[1], campos[2], campos[3]);
    if (!c)
        return false;
    // o gestor fica dono do cliente (destrói-o se o recusar)
    return gestor_clientes_inserir(gc, c);
}
 
 
static bool processar_vendedor (char **campos, int n, void *ctx) {
    GestorVendedores *gv = (GestorVendedores *) ctx;
    if (!validar_linha_vendedor((const char **)campos, n))
        return false;
    Vendedor *v = vendedor_novo(campos[0], campos[1], campos[2], campos[3]);
    if (!v)
        return false;
    return gestor_vendedores_inserir(gv, v);
}
 
 
// produtos precisam do gestor de vendedores para confirmar que o vendedor existe
static bool processar_produto (char **campos, int n, void *ctx) {
    CtxProdutos *c = (CtxProdutos *) ctx;
    // 1.º o formato dos campos
    if (!validar_linha_produto((const char **)campos, n))
        return false;
    // 2.º a cascata: o vendedor tem de existir no gestor
    // um vendedor inválido nunca entrou lá, por isso o produto também falha
    if (gestor_vendedores_procurar(c->gv, campos[4]) == NULL)
        return false;
    // a linha já foi validada, aqui só se tiram os valores convertidos
    int64_t cents;
    EstadoProduto estado;
    validar_preco(campos [3], &cents);
    validar_estado_produto(campos [5], &estado);
    Produto *p = produto_novo (campos [0], campos [1], campos [2] , cents, campos [4], estado);
    if (!p)
        return false;
    // o gestor destrói o produto se o recusar, por isso não se destrói aqui
    return gestor_produtos_inserir(c->gp, p);
}
 
 
// encomendas precisam do gestor de clientes para confirmar que o cliente existe
static bool processar_encomenda (char **campos, int n, void *ctx) {
    CtxEncomendas *c = (CtxEncomendas *) ctx;
    if (!validar_linha_encomenda((const char **)campos, n))
        return false;
    // cascata: o id_cliente é o campo 1 (a encomenda só tem 4 campos)
    const Cliente *cli = gestor_clientes_procurar(c->gc, campos[1]);
    if (cli == NULL)
        return false;
    // uma encomenda cancelada é válida, o estado só a exclui das estatísticas
    EstadoEncomenda estado;
    validar_estado_encomenda (campos[3], &estado);
    Encomenda *e = encomenda_nova (campos [0], campos [1], campos [2] , estado);
    if (!e)
        return false;
    // o gestor destrói a encomenda se a recusar

    if(!gestor_encomendas_inserir(c->ge, e)) 
        return false;

    gestor_estatisticas_registrar_encomenda(c->gs, get_cliente_id(cli), estado);

    return true;
}
 
 
// as linhas dependem de três gestores e do índice: encomendas e produtos (consulta), estatísticas e índice de compras (atualizam)
static bool processar_linha (char **campos, int n, void *ctx) {
    CtxLinhas *c = (CtxLinhas *) ctx;
    if (!validar_linha_linhas_encomenda((const char **)campos, n))
        return false;
    // cascata: a encomenda e o produto têm de existir
    // guardam-se os ponteiros porque se precisam de ids e do estado mais abaixo
    const Encomenda *enc = gestor_encomendas_procurar(c->ge, campos[0]);
    if (enc == NULL)
        return false;
    const Produto *prod = gestor_produtos_procurar(c->gp, campos[1]);
    if (prod == NULL)
        return false;
    int quantidade;
    int64_t cents;
    validar_quantidade (campos [2], &quantidade);
    validar_preco(campos[3], &cents);
    // a linha aponta para os ids da encomenda e do produto que já existem
    // em vez de os copiar com strdup, para poupar memória em milhões de linhas
    LinhaEncomenda *l = linha_encomenda_nova (encomenda_get_id(enc), produto_get_id(prod), quantidade, cents);
    if (!l)
        return false;
    // o par (encomenda, produto) é único: o inserir já verifica se o par existe
    // e devolve false se for repetido, por isso não se procura duas vezes
    if (!gestor_linha_encomenda_inserir(c->gl, l))
        return false;
    // só as linhas aceites contam, e o estado da encomenda diz se entram nas estatísticas
    EstadoEncomenda estado = encomenda_get_estado_encomenda(enc);

    const char *id_cliente = encomenda_get_id_cliente(enc);

    gestor_estatisticas_registrar_linha(c->gs, l, estado);

    gestor_estatisticas_registrar_gasto(c->gs, id_cliente, produto_get_categoria(prod), linha_encomenda_subtotal_cents(l), estado);

    // regista a compra no índice: quem comprou é o dono da encomenda, e o estado serve para o índice ignorar as canceladas
    indice_compras_registrar(c->ic, id_cliente, produto_get_id(prod), estado);
    return true;
}
 
 
// as funções públicas ficam com a mesma assinatura, por isso o main não muda
// cada uma só diz ao carregar_ficheiro que função usar e que gestores lhe dar
 
int carregar_clientes (const char *entrada, const char *erros, GestorClientes *gc) {
    return carregar_ficheiro(entrada, erros, processar_cliente, gc);
}
 
 
int carregar_vendedores (const char *entrada, const char *erros, GestorVendedores *gv) {
    return carregar_ficheiro(entrada, erros, processar_vendedor, gv);
}
 
 
int carregar_produtos (const char *entrada, const char *erros, GestorProdutos *gp, GestorVendedores *gv) {
    CtxProdutos c;
    c.gp = gp;
    c.gv = gv;
    return carregar_ficheiro(entrada, erros, processar_produto, &c);
}
 
 
int carregar_encomendas (const char *entrada, const char *erros, GestorEncomendas *ge, GestorClientes *gc, GestorEstatisticas *gs) {
    CtxEncomendas c;
    c.ge = ge;
    c.gc = gc;
    c.gs = gs;

    return carregar_ficheiro(entrada, erros, processar_encomenda, &c);
}
 
 
int carregar_linhas (const char *entrada, const char *erros, GestorLinhaEncomenda *gl, GestorEncomendas *ge, GestorProdutos *gp, GestorEstatisticas *gs, IndiceCompras *ic) {
    CtxLinhas c;
    c.gl = gl;
    c.ge = ge;
    c.gp = gp;
    c.gs = gs;
    c.ic = ic;
    return carregar_ficheiro(entrada, erros, processar_linha, &c);
}


typedef struct {
    GestorClientes *gc;
    GestorProdutos *gp;
    GestorEstatisticas *gs;
    const IndiceCompras *ic;
} CtxAvaliacoes;


// as avaliações não se guardam: só se validam e se somam aos contadores
static bool processar_avaliacao (char **campos, int n, void *ctx) {
    CtxAvaliacoes *c = (CtxAvaliacoes *) ctx;
    // o formato dos campos
    if (!validar_linha_avaliacao((const char **)campos, n))
        return false;
    //  o cliente tem de existir
    const Cliente *cli = gestor_clientes_procurar(c->gc, campos[1]);
    if (cli == NULL)
        return false;
    // o produto tem de existir
    const Produto *prod = gestor_produtos_procurar(c->gp, campos[2]);
    if (prod == NULL)
        return false;
    // o cliente tem de ter comprado o produto (numa encomenda não cancelada)
    if (!indice_compras_comprou(c->ic, get_cliente_id(cli), produto_get_id(prod)))
        return false;

    int classificacao;
    validar_classificacao(campos[3], &classificacao);
    // usam-se os ids guardados no cliente e no produto, e não os campos,
    // porque a linha_copia é libertada logo a seguir
    return gestor_estatisticas_registrar_avaliacao(c->gs, get_cliente_id(cli), produto_get_id(prod), classificacao);
}

int carregar_avaliacoes (const char *entrada, const char *erros, GestorClientes *gc, GestorProdutos *gp, GestorEstatisticas *gs, const IndiceCompras *ic) {
    CtxAvaliacoes c;
    c.gc = gc;
    c.gp = gp;
    c.gs = gs;
    c.ic = ic;
    return carregar_ficheiro(entrada, erros, processar_avaliacao, &c);
}
