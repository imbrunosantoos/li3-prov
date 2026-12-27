#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "parser.h"
#include "interpretador.h"
#include "queries.h"

#define MAX_ARGS 6

void executar_query(const Dados *d, Output *o, int numero, char *const *args, int n_args)
{
    switch (numero)
        {
        case 1:
            query1(d, o, args, n_args);
            break;

        case 2:
            query2(d, o, args , n_args);
            break;

        case 3:
            query3(d, o, args, n_args);
            break;

        case 5:
            query5(d, o, args, n_args);
            break;
            
        case 6:
            query6(d, o, args, n_args);
            break;
            
        default:
            output_fim_linha(o);
            break;
        }
}

int interpretar_comandos(const Dados *d, const char *caminho_input, double tempos[])
{
    FILE *fp = fopen(caminho_input, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "erro: nao consegui abrir %s\n", caminho_input);
        return -1;
    }

    char *line = NULL;
    size_t cap = 0;

    int N = 0;

    while (getline(&line, &cap, fp) != -1)
    {
        N++;
        line[strcspn(line, "\r\n")] = '\0';

        char *campos[MAX_ARGS];
        int n = separar_campos(line, campos, MAX_ARGS, " ");

        size_t pos = strcspn(campos[0], "S");
        int tem_S = (campos[0][pos] == 'S');
        campos[0][pos] = '\0';
        int numero = atoi(campos[0]);
        char sep = tem_S ? '=' : ';';

        Output *o = output_abrir(N, sep);

        if (o == NULL)
        {
            free(line);
            fclose(fp);
            return -1;
        }

        struct timespec inicio, fim;
        clock_gettime(CLOCK_REALTIME, &inicio);

        executar_query(d, o, numero, campos + 1, n-1 );

        clock_gettime(CLOCK_REALTIME, &fim);
        double decorrido = (fim.tv_sec - inicio.tv_sec) + (fim.tv_nsec - inicio.tv_nsec) / 1e9;

        if (tempos != NULL && numero > 0 && numero < 4)
        {
            tempos[numero] += decorrido;
        }

        output_fechar(o);
    }

    free(line);
    fclose(fp);
    return 0;
}
