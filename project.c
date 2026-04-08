/* iaed26 - ist1117767 - project */
/*
 * Ficheiro principal do projeto IAED.
 * Autor: Pedro Sampaio Vaz – ist1117767
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "project_structs.h"
#include "auxiliares.h"

#define MAX_LINHA 4096
#define MAX_NOME 4096

/* Executa o comando p (criação ou atualização de produtos). */
void cmd_p(App *app)
{
    char ean[14] = "";
    char cod_iva;
    double preco;
    long stock;
    char descricao[Max_descricao_produtos + 1] = "";

    scanf("%13s %c %lf %ld ", ean, &cod_iva, &preco, &stock);

    int c;
    int k = 0;

    while ((c = getchar()) != EOF && c != '\n')
    {
        descricao[k++] = c;
        if (c == '?' || c == '!' || c == '#' || c == '$' || c == '%' || c == '&' || c == '@')
        {
            printf("invalid charecter in description\n");
            return;
        }
        if (k > Max_descricao_produtos)
        {
            while ((c = getchar()) != EOF && c != '\n') // consome o resto da linha
                ;
            printf("invalid description\n");
            return;
        }
    }
    descricao[k] = '\0';

    if (!valida_EAN(ean))
    {
        printf("invalid ean\n");
        return;
    }

    if (!isupper((unsigned char)descricao[0]) && (unsigned char)descricao[0] < 0xC0) // eltras maiusculas e com acento
    {
        printf("invalid description\n");
        return;
    }

    int iva_valido = 0;
    for (int j = 0; j < app->iva.n; j++)
        if (app->iva.v[j].codigo == cod_iva)
            iva_valido = 1;

    if (!iva_valido)
    {
        printf("invalid iva\n");
        return;
    }

    if (preco <= 0)
    {
        printf("invalid price\n");
        return;
    }

    if (stock < 0)
    {
        printf("invalid quantity\n");
        return;
    }

    for (int i = 0; i < app->produtos.n; i++)
    {
        if (strcmp(app->produtos.v[i].ean, ean) == 0) // ja existe o produto
        {
            Produto *p = &app->produtos.v[i];

            int no_cesto = 0;
            for (int j = 0; j < app->cesto.n; j++)
            {
                if (strcmp(app->cesto.v[j].ean, ean) == 0)
                {
                    no_cesto = 1;
                    break;
                }
            }
            if (no_cesto)
            {
                printf("product in use\n");
                return;
            }

            p->cod_iva = cod_iva;
            p->preco = preco;
            p->stock += stock;
            printf("%ld\n", p->stock);
            return;
        }
    }
    if (!valida_IVA(&app->iva, cod_iva))
    {
        printf("invalid iva\n");
        return;
    }
    if (preco < 0)
    {
        printf("invalid price\n");
        return;
    }

    if (stock < 0)
    {
        printf("invalid quantity\n");
        return;
    }

    if (app->produtos.n >= Max_Produtos)
    {
        printf("invalid product\n");
        return;
    }

    Produto *p = &app->produtos.v[app->produtos.n];
    strcpy(p->ean, ean);
    p->cod_iva = cod_iva;
    p->preco = preco;
    p->stock = stock;
    p->vendido = 0;
    strcpy(p->descricao, descricao);

    printf("%ld\n", p->stock);
    app->produtos.n++;
}

/* Executa o comando l: lista produtos do sistema. */
void cmd_l(App *app)
{
    // in: l [ <wildcard> { <wildcard> } ]
    // out: <ean> <iva> <preço> <quantidade-vendida> <quantidade-disponível> <descrição>
    char linha[MAX_LINHA];
    if (!fgets(linha, sizeof linha, stdin))
        return;

    char *wc = strtok(linha, " \t\r\n");

    if (wc == NULL || (wc[0] == '*' && wc[1] == '\0'))
    {
        int printed = 0;
        for (int i = 0; i < app->produtos.n; i++)
        {
            if (app->produtos.v[i].stock > 0)
            {
                printf("%s %c %.2f %ld %ld %s\n",
                       app->produtos.v[i].ean,
                       app->produtos.v[i].cod_iva,
                       app->produtos.v[i].preco,
                       app->produtos.v[i].vendido,
                       app->produtos.v[i].stock,
                       app->produtos.v[i].descricao);
                printed = 1;
            }
        }
        if (!printed)
            printf("*: no such product\n");
        return;
    }

    while (wc != NULL)
    {
        int encontrou = 0;
        for (int i = 0; i < app->produtos.n; i++)
        {
            if (app->produtos.v[i].stock <= 0)
                continue;
            if (match(wc, app->produtos.v[i].ean))
            {
                printf("%s %c %.2f %ld %ld %s\n",
                       app->produtos.v[i].ean,
                       app->produtos.v[i].cod_iva,
                       app->produtos.v[i].preco,
                       app->produtos.v[i].vendido,
                       app->produtos.v[i].stock,
                       app->produtos.v[i].descricao);
                encontrou = 1;
            }
        }
        if (!encontrou)
            printf("%s: no such product\n", wc);
        wc = strtok(NULL, " \t\r\n");
    }
}

/* Executa o comando a: adiciona ou remove produtos do cesto. */
void cmd_a(App *app)
{
    if (app->cesto.n == app->cesto.capacidade)
    {
        int nova_cap = (app->cesto.capacidade == 0 ? 4 : app->cesto.capacidade * 2);
        app->cesto.v = realloc(app->cesto.v, nova_cap * sizeof(Linha_Cesto));
        app->cesto.capacidade = nova_cap;
    }
    app->cesto.v[app->cesto.n].quantidade = 0;
    app->cesto.v[app->cesto.n].ean[0] = '\0';

    char linha[MAX_LINHA];
    if (!fgets(linha, sizeof linha, stdin))
        return;

    char *textos[2];
    char *palavra = strtok(linha, " \t\r\n");
    int cont = 0;

    while (palavra != NULL && cont < 2)
    {
        textos[cont++] = palavra;
        palavra = strtok(NULL, " \t\r\n");
    }

    /* ----------- Sem argumentos: listar cesto ----------- */
    if (cont == 0)
    {

        insertion_sort(&app->cesto); // por codigo ean
        for (int i = 0; i < app->cesto.n; i++)
        {
            if (app->cesto.v[i].quantidade <= 0)
                continue;

            for (int j = 0; j < app->produtos.n; j++)
            {

                if (strcmp(app->cesto.v[i].ean,
                           app->produtos.v[j].ean) == 0)
                {

                    for (int k = 0; k < app->iva.n; k++)
                    {
                        if (app->iva.v[k].codigo ==
                            app->produtos.v[j]
                                .cod_iva)
                        {

                            int iva = app->iva.v[k]
                                          .percentagem;

                            double preco_iv =
                                arredonda(
                                    app->produtos
                                        .v[j]
                                        .preco *
                                    app->cesto
                                        .v[i]
                                        .quantidade *
                                    (1 + iva /
                                             100.0));

                            printf("%c %.2f %ld %.2f %s\n",
                                   app->produtos.v[j]
                                       .cod_iva,
                                   app->produtos.v[j]
                                       .preco,
                                   app->cesto.v[i]
                                       .quantidade,
                                   preco_iv,
                                   app->produtos.v[j]
                                       .descricao);
                        }
                    }
                }
            }
        }

        return;
    }

    /* ----------- Argumentos: quantidade + ean ----------- */
    char *ean_procurado = (cont == 1 ? textos[0] : textos[1]);
    long quantidade = (cont == 1 ? 1 : strtol(textos[0], NULL, 10));

    /* Validar EAN */
    if (!valida_EAN(ean_procurado))
    {
        printf("invalid ean\n");
        return;
    }

    /* Procurar produto */
    int prod_idx = -1;
    for (int i = 0; i < app->produtos.n; i++)
    {
        if (strcmp(app->produtos.v[i].ean, ean_procurado) == 0)
        {
            prod_idx = i;
            break;
        }
    }

    if (prod_idx == -1)
    {
        printf("%s: no such product\n", ean_procurado);
        return;
    }

    /* Verificar stock */
    if (quantidade > 0 &&
        app->produtos.v[prod_idx].stock < quantidade)
    {

        printf("no stock\n");
        return;
    }

    /* Produto já no cesto? */
    for (int i = 0; i < app->cesto.n; i++)
    {

        if (strcmp(app->cesto.v[i].ean, ean_procurado) == 0)
        {

            /* Remoção maior que existente? */
            if (quantidade < 0 &&
                app->cesto.v[i].quantidade + quantidade < 0)
            {

                printf("invalid quantity\n");
                return;
            }

            app->cesto.v[i].quantidade += quantidade;
            app->produtos.v[prod_idx].stock -= quantidade;
            app->produtos.v[prod_idx].vendido += quantidade;

            /* Calcular preço final */
            int iva = 0;
            for (int k = 0; k < app->iva.n; k++)
            {
                if (app->iva.v[k].codigo ==
                    app->produtos.v[prod_idx].cod_iva)
                {
                    iva = app->iva.v[k].percentagem;
                    break;
                }
            }

            double total = arredonda(
                app->produtos.v[prod_idx].preco *
                app->cesto.v[i].quantidade *
                (1 + iva / 100.0));

            printf("%c %.2f %ld %.2f %s\n",
                   app->produtos.v[prod_idx].cod_iva,
                   app->produtos.v[prod_idx].preco,
                   app->cesto.v[i].quantidade,
                   total,
                   app->produtos.v[prod_idx].descricao);

            return;
        }
    }

    /* ----------- Não estava no cesto → inserir ----------- */

    strcpy(app->cesto.v[app->cesto.n].ean, ean_procurado);
    app->cesto.v[app->cesto.n].quantidade = quantidade;
    app->cesto.n++;

    app->produtos.v[prod_idx].stock -= quantidade;
    app->produtos.v[prod_idx].vendido += quantidade;

    /* Calcular e imprimir info */
    int iva = 0;
    for (int k = 0; k < app->iva.n; k++)
    {
        if (app->iva.v[k].codigo ==
            app->produtos.v[prod_idx].cod_iva)
        {
            iva = app->iva.v[k].percentagem;
            break;
        }
    }

    double preco_iv = arredonda(
        app->produtos.v[prod_idx].preco * quantidade *
        (1 + iva / 100.0));

    printf("%c %.2f %ld %.2f %s\n",
           app->produtos.v[prod_idx].cod_iva,
           app->produtos.v[prod_idx].preco,
           quantidade,
           preco_iv,
           app->produtos.v[prod_idx].descricao);
}

/* Executa o comando r: imprime resumo de faturação ou de produto. */
void cmd_r(App *app)
{
    char linha[256];
    if (!fgets(linha, sizeof linha, stdin))
        return;

    char *ean = strtok(linha, " \t\r\n");

    /* ----------- Sem argumentos ----------- */
    if (ean == NULL)
    {
        long total_items = 0;
        double total_valor = 0;

        for (int i = 0; i < app->faturas.n; i++)
        {
            total_items += app->faturas.v[i].num_produtos;
            total_valor += app->faturas.v[i].valor;
        }

        printf("%ld %d %.2f\n",
               total_items,
               app->faturas.n_total_faturas,
               total_valor);

        for (int i = 0; i < app->iva.n; i++)
        {
            printf("%c %d%%\n",
                   app->iva.v[i].codigo,
                   app->iva.v[i].percentagem);
        }

        return;
    }

    /* ----------- Validar EAN ----------- */
    if (!valida_EAN(ean))
    {
        printf("invalid ean\n");
        return;
    }

    /* ----------- Procurar produto ----------- */
    int found = 0;

    for (int i = 0; i < app->produtos.n; i++)
    {
        if (strcmp(app->produtos.v[i].ean, ean) == 0)
        {

            printf("%ld %ld %s\n",
                   app->produtos.v[i].stock,
                   app->produtos.v[i].vendido,
                   app->produtos.v[i].descricao);

            found = 1;
        }
    }

    if (!found)
        printf("%s: no such product\n", ean);
}

/* Executa o comando f: emite uma fatura com os produtos do cesto. */
void cmd_f(App *app)
{
    long nif = -1;
    char nome[MAX_NOME] = "";
    char linha[MAX_LINHA];

    if (!fgets(linha, sizeof linha, stdin))
        return;

    /* Remover \n \r finais */
    int llen = strlen(linha);

    while (llen > 0 &&
           (linha[llen - 1] == '\n' || linha[llen - 1] == '\r'))
    {

        linha[--llen] = '\0';
    }

    /* Saltar espaços/tabs iniciais */
    char *p = linha;
    while (*p == ' ' || *p == '\t')
        p++;

    /* ----------- Caso especial: error ----------- */
    if (strcmp(p, "error") == 0)
    {

        for (int i = 0; i < app->cesto.n; i++)
        {
            for (int j = 0; j < app->produtos.n; j++)
            {

                if (strcmp(app->cesto.v[i].ean,
                           app->produtos.v[j].ean) == 0)
                {

                    app->produtos.v[j].stock +=
                        app->cesto.v[i].quantidade;

                    app->produtos.v[j].vendido -=
                        app->cesto.v[i].quantidade;
                }
            }
        }

        app->cesto.n = 0;
        return;
    }

    /* ----------- Caso 1: f sozinho ----------- */
    if (*p == '\0')
    {

        aux_f(app);

        Fatura *f = &app->faturas.v[app->faturas.n];

        f->nif = 999999999;
        f->nome = malloc(strlen("Cliente final") + 1);
        strcpy(f->nome, "Cliente final");
        f->num_seq = app->cont_sequencial++;

        app->faturas.n++;
        app->faturas.n_total_faturas++;

        app->cesto.n = 0;
        return;
    }

    /* ----------- Caso 2 e 3 ----------- */
    char primeiro[MAX_NOME];
    int ti = 0;
    char *q = p;

    while (*q && *q != ' ' && *q != '\t')
        primeiro[ti++] = *q++;

    primeiro[ti] = '\0';

    while (*q == ' ' || *q == '\t')
        q++;

    int so_digitos = 1;

    for (int i = 0; primeiro[i]; i++)
    {
        if (!isdigit((unsigned char)primeiro[i]))
        {
            so_digitos = 0;
            break;
        }
    }

    if (so_digitos && primeiro[0] != '\0')
    {

        if (strlen(primeiro) != 9)
        {
            printf("%s: no such nif\n", primeiro);
            return;
        }

        nif = strtol(primeiro, NULL, 10);

        if (*q != '\0')
            strcpy(nome, q);
        else
            strcpy(nome, "Cliente final");
    }
    else
    {

        nif = 999999999;
        strcpy(nome, p);
    }

    /* ----------- Remover aspas ----------- */
    int nlen = strlen(nome);

    if (nlen >= 2 && nome[0] == '"' && nome[nlen - 1] == '"')
    {

        nome[nlen - 1] = '\0';

        for (int i = 0; nome[i + 1]; i++)
            nome[i] = nome[i + 1];

        nome[nlen - 2] = '\0';
    }

    /* ----------- Validar nome ----------- */
    if (!valida_nome(nome))
    {
        printf("invalid name\n");
        return;
    }

    /* ----------- Criar fatura ----------- */
    aux_f(app);

    Fatura *f = &app->faturas.v[app->faturas.n];

    f->nif = nif;
    f->nome = malloc(strlen(nome) + 1);
    strcpy(f->nome, nome);
    f->num_seq = app->cont_sequencial++;

    app->faturas.n++;
    app->faturas.n_total_faturas++;

    app->cesto.n = 0;
}

/* Executa o comando c: lista faturas do sistema ou de um cliente. */
void cmd_c(App *app)
{
    int c;

    /* Saltar espaços entre 'c' e o argumento */
    while ((c = getchar()) == ' ' || c == '\t')
        ;

    char linha[MAX_LINHA];
    int k = 0;

    if (c != '\n' && c != EOF)
    {
        linha[k++] = c;
        while ((c = getchar()) != '\n' && c != EOF)
            linha[k++] = c;
    }

    linha[k] = '\0';

    char *valor = strtok(linha, "\r\n");
    char *textos[2];
    int cont = 0;
    long valor_min = 0;
    while (valor != NULL && cont < 2)
    {
        textos[cont++] = valor;
        valor_min = strtol(valor, NULL, 10);
        char *nome = strtok(NULL, " \t\r\n");
        if (nome != NULL && cont < 2)
        {
            textos[cont++] = nome;
        }
    }

    /* ----------- Sem argumento: listar tudo ----------- */
    if (cont == 0)
    {

        insertion_sort_faturas(&app->faturas);

        for (int i = 0; i < app->faturas.n; i++)
        {

            Fatura *f = &app->faturas.v[i];
            printf("%d %.2f %s\n",
                   f->num_seq, f->valor, f->nome);
        }

        return;
    }
    if (cont == 1)
    {
        insertion_sort_faturas(&app->faturas);

        for (int i = 0; i < app->faturas.n; i++)
        {

            Fatura *f = &app->faturas.v[i];
            if (f->valor > valor_min)
            {
                printf("%d %.2f %s\n",
                       f->num_seq, f->valor, f->nome);
            }
        }

        return;
    }

    /* ----------- Validar nome ----------- */
    if (!valida_nome(textos[1]))
    {
        printf("invalid name\n");
        return;
    }

    /* ----------- Listar faturas desse cliente ----------- */
    int found_cont = 0;

    for (int i = 0; i < app->faturas.n; i++)
    {

        if (strcmp(app->faturas.v[i].nome, textos[1]) == 0)
        {

            found_cont++;
            if (app->faturas.v[i].valor > valor_min)
            {
                printf("%d %.2f %s\n",
                       app->faturas.v[i].num_seq,
                       app->faturas.v[i].valor,
                       app->faturas.v[i].nome);
            }
        }
    }

    if (found_cont == 0)
        printf("%s: no such client\n", textos[1]);
}

/* Executa o comando d: apaga produtos ou faturas. */
void cmd_d(App *app)
{
    char linha[MAX_LINHA];
    fgets(linha, sizeof linha, stdin);

    long numero, quantidade;
    int lidos = sscanf(linha, "%ld %ld", &numero, &quantidade);

    /* ----------- Caso 1: apagar fatura ----------- */
    if (lidos == 1)
    {

        for (int i = 0; i < app->faturas.n; i++)
        {

            if (app->faturas.v[i].num_seq == numero)
            {

                printf("%.2f %ld %s\n",
                       app->faturas.v[i].valor,
                       app->faturas.v[i].nif,
                       app->faturas.v[i].nome);

                free(app->faturas.v[i].nome);

                for (int j = i;
                     j < app->faturas.n - 1; j++)
                {

                    app->faturas.v[j] =
                        app->faturas.v[j + 1];
                }

                app->faturas.n--;
                return;
            }
        }

        printf("%ld: no such invoice\n", numero);
        return;
    }

    /* ----------- Caso 2: remover stock de produto ----------- */
    char ean[20];
    sprintf(ean, "%ld", numero);

    if (!valida_EAN(ean))
    {
        printf("invalid ean\n");
        return;
    }

    for (int i = 0; i < app->produtos.n; i++)
    {

        if (strcmp(app->produtos.v[i].ean, ean) == 0)
        {

            /* Produto no cesto? */
            int no_cesto = 0;

            for (int j = 0; j < app->cesto.n; j++)
            {
                if (strcmp(app->cesto.v[j].ean,
                           ean) == 0)
                {
                    no_cesto = 1;
                    break;
                }
            }

            if (no_cesto)
            {
                printf("product in use\n");
                return;
            }

            /* Validar quantidade */
            if (quantidade <= 0 ||
                quantidade > app->produtos.v[i].stock)
            {

                printf("invalid quantity\n");
                return;
            }

            /* Reduzir stock */
            app->produtos.v[i].stock -= quantidade;

            printf("%ld %s\n",
                   app->produtos.v[i].stock,
                   app->produtos.v[i].descricao);

            /* Remover produto se stock == 0 */
            if (app->produtos.v[i].stock == 0)
            {

                for (int j = i;
                     j < app->produtos.n - 1; j++)
                {

                    app->produtos.v[j] =
                        app->produtos.v[j + 1];
                }

                app->produtos.n--;
            }

            return;
        }
    }

    printf("%s: no such product\n", ean);
}

void cmd_v(App *app) // v <nome-cliente> <novo-nif>
{
    char nome_cliente[50] = '\0';
    long novo_nif = 0;
    scanf("%s %ld", nome_cliente, &novo_nif);

    int nome_found = 0;
    int cont_alterado = 0;
    for (int i = 0; i < app->faturas.n; i++)
    {
        if (strcmp(app->faturas.v[i].nome, nome_cliente))
        {
            nome_found++;
            app->faturas.v[i].nif = novo_nif;
            cont_alterado++;
        }
    }
    if (nome_found == 0)
    {
        printf("%s: no such client\n", nome_cliente);
    }
    printf("%d\n", cont_alterado);
}

/* Inicializa a aplicação e carrega a tabela de IVA. */
int app_inicial(App *app, const char *ficheiro_iva)
{
    app->iva.n = 0;
    app->produtos.n = 0;

    app->cesto.v = NULL;
    app->cesto.n = 0;
    app->cesto.capacidade = 0;

    app->faturas.v = NULL;
    app->faturas.n = 0;
    app->faturas.n_total_faturas = 0;
    app->faturas.capacidade = 0;

    app->cont_sequencial = 1;

    if (ficheiro_iva != NULL)
    {

        FILE *f = fopen(ficheiro_iva, "r");
        if (f != NULL)
        {

            char codigo;
            int percentagem;

            while (fscanf(f, " %c %d",
                          &codigo, &percentagem) == 2)
            {

                app->iva.v[app->iva.n++] =
                    (Iva_input){codigo, percentagem};
            }

            fclose(f);

            insertion_sort_iva(&app->iva);
            return 1;
        }
    }

    /* IVA por defeito */
    app->iva.v[app->iva.n++] = (Iva_input){'A', 0};
    app->iva.v[app->iva.n++] = (Iva_input){'B', 6};
    app->iva.v[app->iva.n++] = (Iva_input){'C', 13};
    app->iva.v[app->iva.n++] = (Iva_input){'D', 23};

    return 1;
}

/* Liberta toda a memória dinâmica da aplicação. */
void app_livre(App *app)
{
    for (int i = 0; i < app->faturas.n; i++)
    {
        free(app->faturas.v[i].nome);
        app->faturas.v[i].nome = NULL;
    }

    free(app->cesto.v);
    app->cesto.v = NULL;
    app->cesto.n = 0;
    app->cesto.capacidade = 0;

    free(app->faturas.v);
    app->faturas.v = NULL;
    app->faturas.n = 0;
    app->faturas.capacidade = 0;
}

/* Função principal do programa. */
int main(int argc, char **argv)
{
    int c;
    App app;

    if (!app_inicial(&app, (argc > 1 ? argv[1] : NULL)))
    {
        printf("%s\n", "No memory");
        return 0;
    }

    while ((c = getchar()) != EOF)
    {

        switch (c)
        {

        case 'q':
            app_livre(&app);
            return 0;

        case 'p':
            cmd_p(&app);
            break;

        case 'l':
            cmd_l(&app);
            break;

        case 'a':
            cmd_a(&app);
            break;

        case 'r':
            cmd_r(&app);
            break;

        case 'f':
            cmd_f(&app);
            break;

        case 'd':
            cmd_d(&app);
            break;

        case 'c':
            cmd_c(&app);
            break;
        case 'v':
            cmd_v(&app);
            break;

        default:
            break;
        }
    }

    app_livre(&app);
    return 0;
}