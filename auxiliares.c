/*
 * Ficheiro de funcoes auxiliares do projeto IAED.
 * Autor: Pedro Sampaio Vaz – ist1117767
 */
#include "auxiliares.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

/* Verifica se um código EAN é válido. */
int valida_EAN(const char *ean)
{
    int len = strlen(ean);
    if (!(len == 8 || len == 13))
        return 0;

    for (int i = 0; i < len; i++)
        if (!isdigit((unsigned char)ean[i]))
            return 0;

    int soma = 0;
    for (int i = 0; i < len - 1; i++)
        soma += (i % 2 == 0) ? (ean[i] - '0') : 3 * (ean[i] - '0');

    int digito = (10 - (soma % 10)) % 10;
    return (ean[len - 1] - '0') == digito;
}

/* Verifica se um código de IVA existe. */
int valida_IVA(Tabela_iva *t, char codigo)
{
    for (int i = 0; i < t->n; i++)
        if (t->v[i].codigo == codigo)
            return 1;
    return 0;
}

/* Verifica se um nome de cliente é válido.*/
int valida_nome(const char *nome)
{
    if (nome == NULL || nome[0] == '\0')
        return 0;
    return isalpha((unsigned char)nome[0]);
}

/* Procura um produto na tabela de produtos pelo EAN. */
Produto *procura_produto(Tabela_produtos *t, const char *ean)
{
    for (int i = 0; i < t->n; i++)
        if (strcmp(t->v[i].ean, ean) == 0)
            return &t->v[i];
    return NULL;
}

/* Verifica se um produto existe no cesto. */
int produto_no_cesto(Cesto *c, const char *ean)
{
    for (int i = 0; i < c->n; i++)
        if (strcmp(c->v[i].ean, ean) == 0)
            return 1;
    return 0;
}

/* Arredonda um valor monetário a duas casas decimais. */
double arredonda(double x)
{
    return (long)(x * 100 + 0.5 + 1e-9) / 100.0;
}

/* Ordena a tabela de IVA por código (ordem alfabética). */
void insertion_sort_iva(Tabela_iva *t)
{
    for (int i = 1; i < t->n; i++)
    {
        Iva_input temp = t->v[i];
        int j = i - 1;
        while (j >= 0 && t->v[j].codigo > temp.codigo)
        {
            t->v[j + 1] = t->v[j];
            j--;
        }
        t->v[j + 1] = temp;
    }
}

/* Compara um texto com um padrão contendo*/
int match(const char *pattern, const char *text)
{
    while (*pattern && *text)
    {
        if (*pattern == '?')
        {
            pattern++;
            text++;
        }
        else if (*pattern == '*')
        {
            pattern++;
            if (*pattern == '\0')
                return 1;

            while (*text)
            {
                if (match(pattern, text))
                    return 1;
                text++;
            }
            return 0;
        }
        else
        {
            if (*pattern != *text)
                return 0;
            pattern++;
            text++;
        }
    }
    if (*pattern == '*' && pattern[1] == '\0')
        return 1;
    return (*pattern == '\0' && *text == '\0');
}

/* Ordena o cesto por código EAN. */
void insertion_sort(Cesto *c)
{
    for (int i = 1; i < c->n; i++)
    {
        Linha_Cesto temp = c->v[i];
        int j = i - 1;
        while (j >= 0 && strcmp(c->v[j].ean, temp.ean) > 0)
        {
            c->v[j + 1] = c->v[j];
            j--;
        }
        c->v[j + 1] = temp;
    }
}

/* Ordena as faturas por nome do cliente. */
void insertion_sort_faturas(Tabela_Faturas *t)
{
    for (int i = 1; i < t->n; i++)
    {
        Fatura temp = t->v[i];
        int j = i - 1;
        while (j >= 0 && strcmp(t->v[j].nome, temp.nome) > 0)
        {
            t->v[j + 1] = t->v[j];
            j--;
        }
        t->v[j + 1] = temp;
    }
}

/* Calcula o valor total e número de produtos da fatura. */
void aux_f(App *app)
{
    if (app->faturas.n == app->faturas.capacidade)
    {
        int nova_cap = app->faturas.capacidade == 0 ? 4 : app->faturas.capacidade * 2;
        app->faturas.v = realloc(app->faturas.v, nova_cap * sizeof(Fatura));
        app->faturas.capacidade = nova_cap;
    }
    Fatura *f = &app->faturas.v[app->faturas.n];
    f->num_produtos = 0;
    f->valor = 0;
    for (int i = 0; i < app->cesto.n; i++)
    {
        f->num_produtos += app->cesto.v[i].quantidade;

        Produto *p = procura_produto(&app->produtos, app->cesto.v[i].ean);
        if (!p)
            continue;

        int iva = 0;
        for (int k = 0; k < app->iva.n; k++)
            if (app->iva.v[k].codigo == p->cod_iva)
                iva = app->iva.v[k].percentagem;

        double total = p->preco * app->cesto.v[i].quantidade * (1 + iva / 100.0);
        f->valor += arredonda(total);
    }
    printf("%ld %.2f %ld\n", f->num_produtos, f->valor, app->cont_sequencial);
}
