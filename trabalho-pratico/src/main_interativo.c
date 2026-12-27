#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dados.h"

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

    dados_destruir(d);
    
    return 0;
}
