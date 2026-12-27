#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dados.h"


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
 * @brief Main do programa interativo que ainda vai ser implementado numa próxima semana.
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

    while((opc = ler_opcao()) != 0)
    {
        if (opc == -1)
        {
            fprintf(stderr, "Opção inválida!\n");
        }
        else
        {
             printf ("Escolheu a query %d\n", opc);
        }
    }
    dados_destruir(d);
    
    return 0;
}
