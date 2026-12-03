#include "output.h"
#include <stdio.h>
#include <stdbool.h>
#include <sys/stat.h>
#include <stdlib.h>

struct output
{
    FILE *ficheiro;
    char separador;
    bool primeiro_campo;
};

/**
 * @brief       Função auxiliar que cria o output.
 * @param f     Ficheiro do output.
 * @param sep   Separador entre campos (';' normal ou '=' na variante S)
 * @return      O Output criado, ou NULL se não houver memória (nesse caso fecha f, exceto se for o stdout).
 */
static Output *criar_output(FILE *f, char sep)
{
    Output *o = malloc(sizeof(Output));
    if (o == NULL)
    {
        if (f != stdout)
            fclose(f);
        return NULL;
    }

    o->ficheiro = f;
    o->primeiro_campo = true;
    o->separador = sep;

    return o;
}

Output *output_abrir(int n_comando, char sep)
{
    mkdir("resultados", 0755);

    char nome_ficheiro[64];
    snprintf(nome_ficheiro, sizeof(nome_ficheiro), "resultados/command%d_output.txt", n_comando);

    FILE *out = fopen(nome_ficheiro, "w");
    if (out == NULL)
        return NULL;

    return criar_output(out, sep);
}

Output *output_ecra(char sep)
{
    return criar_output(stdout, sep);
}

void output_campo(Output *o, const char *campo)
{
    if (o->primeiro_campo == false)
    {
        fprintf(o->ficheiro, "%c", o->separador);
    }
    fprintf(o->ficheiro, "%s", campo);
    o->primeiro_campo = false;
}

void output_fim_linha(Output *o)
{
    fprintf(o->ficheiro, "\n");
    o->primeiro_campo = true;
}

void output_fechar(Output *o)
{
    if (o == NULL)
        return;
    if (o->ficheiro != stdout)
        fclose(o->ficheiro);
    free(o);
}