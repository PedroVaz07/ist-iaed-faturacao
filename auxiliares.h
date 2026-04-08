#ifndef AUXILIARES_H
#define AUXILIARES_H

#include "project_structs.h"

/* --------- Ordenações --------- */
void insertion_sort_iva(Tabela_iva *t);
void insertion_sort(Cesto *c);
void insertion_sort_faturas(Tabela_Faturas *t);

/* --------- Funções de validação --------- */
int valida_EAN(const char *ean);
int valida_IVA(Tabela_iva *t, char codigo);
int valida_nome(const char *nome);

/* --------- Funções de busca / acesso --------- */
Produto *procura_produto(Tabela_produtos *t, const char *ean);
int produto_no_cesto(Cesto *c, const char *ean);

/* --------- Funções diversas --------- */
double arredonda(double x);
int match(const char *pattern, const char *text);
void aux_f(App *app);

#endif