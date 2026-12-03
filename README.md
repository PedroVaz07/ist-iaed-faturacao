# Sistema de Faturação em C — IAED

Projeto da cadeira **Introdução aos Algoritmos e Estruturas de Dados (IAED)** da Licenciatura em Engenharia Informática e de Computadores (LEIC-A), Instituto Superior Técnico.

| | |
|---|---|
| **Semestre** | 2.º semestre de 2025/2026 |
| **Data de entrega** | 6 de abril de 2026 (teste prático a 8 de abril de 2026) |
| **Autor** | Pedro Sampaio Vaz (projeto individual) |
| **Linguagem** | C (gcc, `-Wall -Wextra -Werror`) |

## O que faz

Um sistema de faturação de produtos que funciona por comandos no terminal. O utilizador regista produtos, coloca-os num cesto de compras e emite faturas associadas a clientes (NIF e nome).

| Comando | Ação |
|:---:|---|
| `p` | regista um produto (código EAN-8/EAN-13 com dígito de verificação, preço, classe de IVA, stock) |
| `l` | lista os produtos |
| `a` | adiciona uma quantidade de um produto ao cesto |
| `f` | fatura o conteúdo do cesto |
| `r` | resumo de faturação e existências |
| `d` | apaga produtos ou faturas |
| `c` | lista as faturas de um cliente |
| `v` | altera o NIF das faturas de um cliente (acrescentado no teste prático) |
| `q` | termina o programa |

## Destaques técnicos

- Sem variáveis globais: todo o estado vive numa estrutura `App` passada aos comandos.
- Cesto e faturas em **memória dinâmica** (`malloc`/`realloc`), sem limites fixos no número de faturas nem no tamanho do nome do cliente, e com toda a memória libertada no fim.
- Validação de códigos EAN-13 e EAN-8 pelo dígito de verificação.
- Código dividido em `project.c` (comandos), `auxiliares.c/.h` (funções auxiliares) e `project_structs.h` (estruturas de dados).

## Compilar e executar

```bash
gcc -O3 -Wall -Wextra -Werror -Wno-unused-result -o proj *.c
./proj [ficheiro_iva] < input.txt
```

O enunciado completo está em [`enunciado/enunciado.md`](enunciado/enunciado.md).
