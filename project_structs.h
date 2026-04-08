#ifndef PROJECT_STRUCTS_H
#define PROJECT_STRUCTS_H

#define Max_cod_IVA 26
#define Max_Produtos 10000
#define Max_descricao_produtos 50

typedef struct
{
    char codigo;
    int percentagem;
} Iva_input;

typedef struct
{
    char ean[14];
    char cod_iva;
    double preco;
    long stock;
    long vendido;
    char descricao[51];
} Produto;

typedef struct
{
    char ean[14];
    long quantidade;
} Linha_Cesto;

typedef struct
{
    char *nome;
    long nif;
    double valor;
    long num_produtos;
    int num_seq;
} Fatura;

typedef struct
{
    Iva_input v[Max_cod_IVA];
    int n;
} Tabela_iva;

typedef struct
{
    Produto v[Max_Produtos];
    int n;
} Tabela_produtos;

typedef struct
{
    Linha_Cesto *v;
    int n;
    int capacidade;
} Cesto;

typedef struct
{
    Fatura *v;
    int n;
    int n_total_faturas;
    int capacidade;
} Tabela_Faturas;

typedef struct
{
    Tabela_iva iva;
    Tabela_produtos produtos;
    Cesto cesto;
    Tabela_Faturas faturas;
    long cont_sequencial;
} App;

#endif