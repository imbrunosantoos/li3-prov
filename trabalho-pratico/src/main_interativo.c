#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dados.h"
#include "validadores.h"
#include "interpretador.h"
#include "output.h"

/**
 * @brief Mostra as queries disponíveis e a opção de sair
 */
static void mostrar_menu(void)
{
    printf("1 - Resumo de um produto\n"
            "2 - Top N produtos mais vendidos\n"
            "3 - Detalhe de uma encomenda\n"
            "4 - Avaliações de um produto\n"
            "5 - Perfil de um cliente\n"
            "6 - Quem comprou este produto também comprou\n"
            "0 - Sair\n");
}

/**
 * @brief          Faz uma pergunta e lê a resposta, sem o fim de linha
 * @param pergunta Texto a mostrar
 * @return         Linha lida (a libertar com free), ou NULL se a entrada acabar (Ctrl+D)
 */
static char *ler_linha(const char *pergunta)
{
    printf("%s", pergunta);

    fflush(stdout);

    char *linha = NULL;
    size_t cap = 0;

    if(getline(&linha, &cap, stdin) == -1)
    {
        free(linha);
        return NULL;
    }
    linha[strcspn(linha, "\r\n")] = '\0';

    return linha;
}

/**
 * @brief          Pede um identificador até ser válido
 * @param pergunta Texto a mostrar
 * @param prefixo  Letra da entidade ('P', 'O' ou 'C')
 * @return         Identificador (a libertar com free), ou NULL se a entrada acabar
 */
static char *ler_id(const char *pergunta, char prefixo)
{   
    char *linha;
    while((linha = ler_linha(pergunta)) != NULL)
    {
        if(validar_id(linha, prefixo)) return linha;

        fprintf(stderr,"Identificador inválido!\n");

        free(linha);
    }

    return NULL;
}   

/**
 * @brief  Pede o número de produtos até ser um inteiro positivo
 * @return N em texto (a libertar com free), ou NULL se a entrada acabar
 */
static char *ler_n(void)
{   
    char *linha;

    while((linha = ler_linha( "Número de produtos (N): ")) != NULL)
    {
        if(validar_quantidade(linha, NULL)) return linha;

        fprintf(stderr,"N tem de ser um inteiro positivo!\n");

        free(linha);
    }

    return NULL;   
}

/**
 * @brief      Pede os argumentos de uma query
 * @param opc  Número da query (1 a 6)
 * @param args Onde guardar os argumentos (2 posições, a libertar com free)
 * @return     Número de argumentos a passar à query
 */
static int ler_argumentos(int opc, char **args)
{
    switch (opc)
    {
    case 1:
    case 4:
        args[0] = ler_id("Identificador do produto: ",'P');

        return 1;

    case 2:
        args[0] = ler_n();
        args[1] = ler_linha("Categoria (Enter para todas): ");

        if(args[1] == NULL || args[1][0] == '\0') return 1;

        return 2;

    case 3:
        args[0] = ler_id("Identificador da encomenda: ",'O');

        return 1;
    
    case 5:
        args[0] = ler_id("Identificador do cliente: ",'C');

        return 1;

    case 6:
        args[0] = ler_id("Identificador do produto: ",'P');
        args[1] = ler_n();

        if (args[1] == NULL) return 1;

        return 2;

    default:
        return 0;
    }
}

/**
 * @brief  Pede o número da query a executar
 * @return 1 a 6 se for uma query, 0 para sair (ou Ctrl+D), -1 se for inválida
 */
static int ler_opcao(void)
{
    char *texto = ler_linha("Que query deseja executar? (0 para sair): ");
    
    int opcao = -1;

    if(texto == NULL) return 0;

    if (texto[0] >= '0' && texto[0] <= '6' && texto[1] == '\0')
            opcao = texto[0] - '0';

    free(texto);

    return opcao;
}

/**
* @brief Programa interativo: carrega o dataset e executa as queries pedidas até o utilizador sair
 */
int main(int argc, char **argv)
{
    if (argc != 1)
    {
        fprintf(stderr, "uso: %s\n",argv[0]);
        return 1;
    }

    Dados *d = NULL;

    while(d == NULL)
    {
        char *linha = ler_linha("Introduza o caminho dos ficheiros de dados [dataset]: ");

        if(linha == NULL)
        {
            return 0;
        }

        const char *pasta = "dataset";

        if(linha[0] != '\0')
        {
            pasta = linha;
        }

        d = dados_carregar(pasta,false);
        if (d == NULL)
        {
            fprintf(stderr, "Não consegui carregar \"%s\", tente outra vez.\n", pasta);
        }

        free(linha);
    }

    printf ("Dataset carregado!\n");

    mostrar_menu();

    int opc;
    Output *o = output_ecra(';');

    

    while((opc = ler_opcao()) != 0)
    {
        if (opc == -1)
        {
            fprintf(stderr, "Opção inválida!\n");
        }
        else
        {
             char *args[2] = {NULL, NULL};

             int n = ler_argumentos(opc,args);

             if(args[0] != NULL) executar_query(d, o, opc, args, n );

             free(args[0]);
             free(args[1]);
        }
    }

    output_fechar(o);

    dados_destruir(d);
    
    return 0;
}
