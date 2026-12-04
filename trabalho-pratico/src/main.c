#include <stdio.h>
#include "interpretador.h"
#include "dados.h"

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "uso: %s <pasta_dataset> <ficheiro_comandos>\n", argv[0]);
        return 1;
    }

    Dados *d = dados_carregar(argv[1], true);

    if (d == NULL)
    {
        fprintf(stderr, "Erro ao criar os Dados!\n");
        return 1;
    }

    if (interpretar_comandos(d, argv[2], NULL) == -1)
    {
        dados_destruir(d);
        fprintf(stderr, "Erro ao processar comandos!\n");
        return 1;
    }

    dados_destruir(d);

    return 0;
}
