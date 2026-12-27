#include <stdio.h>
#include <time.h>
#include <sys/resource.h>
#include "comparador.h"
#include "interpretador.h"
#include "dados.h"
#include "queries.h"

int main(int argc, char **argv)
{
    if (argc != 4)
    {
        fprintf(stderr, "uso: %s <pasta_dataset> <ficheiro_comandos> <pasta_resultados_esperados>\n", argv[0]);
        return 1;
    }

    struct timespec inicio, fim;
    clock_gettime(CLOCK_MONOTONIC, &inicio);

    Dados *d = dados_carregar(argv[1], false);

    if (d == NULL)
    {
        fprintf(stderr, "Erro ao criar os Dados!\n");
        return 1;
    }

    double tempo[N_QUERIES + 1] = {0};
    if (interpretar_comandos(d, argv[2], tempo) == -1)
    {
        dados_destruir(d);
        fprintf(stderr, "Erro ao processar comandos!\n");
        return 1;
    }

    avaliar_resultados(argv[2], argv[3], tempo);

    dados_destruir(d);

    clock_gettime(CLOCK_MONOTONIC, &fim);
    double decorrido = (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9;

    printf("Tempo Total: %.6f s\n", decorrido);

    struct rusage r_usage;
    getrusage(RUSAGE_SELF, &r_usage);
    printf("Memória utilizada: %.2f MB\n", r_usage.ru_maxrss / 1024.0);

    return 0;
}