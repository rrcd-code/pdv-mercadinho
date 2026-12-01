/*
 * estoque.c
 * O vetor de produtos e "static": so este arquivo acessa diretamente.
 * Os demais modulos usam as funcoes publicas declaradas em estoque.h.
 */
#include <stdio.h>
#include <string.h>

#include "estoque.h"
#include "interface.h"
#include "utils.h"
#include "config.h"

static Produto produtos[MAX_PRODUTOS];
static int totalProdutos = 0;

/* ---------------------------------------------------------------------- */
/* Funcoes auxiliares                                                     */
/* ---------------------------------------------------------------------- */

int quantidadeProdutos(void) {
    return totalProdutos;
}

/* Busca linear pelo codigo. Retorna a posicao no vetor ou -1. */
int buscarIndicePorCodigo(int codigo) {
    int i;
    for (i = 0; i < totalProdutos; i++) {
        if (produtos[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

/* Retorna um ponteiro para o produto (permite alterar o original) ou NULL. */
Produto *buscarProdutoPorCodigo(int codigo) {
    int indice = buscarIndicePorCodigo(codigo);
    if (indice == -1) {
        return NULL;
    }
    return &produtos[indice];
}

Produto *obterProdutoPorIndice(int indice) {
    if (indice < 0 || indice >= totalProdutos) {
        return NULL;
    }
    return &produtos[indice];
}

/*
 * Pede um codigo ate encontrar um produto cadastrado.
 * Retorna NULL se o usuario digitar 0 (cancelar).
 */
Produto *lerProdutoExistente(const char *mensagem) {
    Produto *produto;
    int codigo;

    while (1) {
        codigo = lerInteiroNoIntervalo(mensagem, 0, CODIGO_MAXIMO);
        if (codigo == 0) {
            return NULL;
        }
        produto = buscarProdutoPorCodigo(codigo);
        if (produto != NULL) {
            return produto;
        }
        printf("[ERRO] Codigo %d inexistente. Tente novamente ou digite 0.\n", codigo);
    }
}

int estoqueBaixo(const Produto *produto) {
    return produto->quantidade < ESTOQUE_MINIMO;
}

/* Mostra os dados completos de um produto. */
void exibirProduto(const Produto *produto) {
    printf("  Codigo .............: %d\n", produto->codigo);
    printf("  Nome ...............: %s\n", produto->nome);
    printf("  Preco ..............: R$ %.2f\n", produto->preco);
    printf("  Quantidade .........: %d\n", produto->quantidade);
    printf("  Vendidos hoje ......: %d\n", produto->quantidadeVendida);
    printf("  Situacao ...........: %s\n",
           estoqueBaixo(produto) ? "ESTOQUE BAIXO - repor" : "OK");
}

/* ---------------------------------------------------------------------- */
/* Opcoes do menu                                                         */
/* ---------------------------------------------------------------------- */

/* Opcao 1: cadastra um novo produto validando cada campo. */
void cadastrarProduto(void) {
    Produto novo;
    int codigo;

    exibirTitulo("CADASTRAR PRODUTO");

    if (totalProdutos >= MAX_PRODUTOS) {
        printf("[ERRO] Limite de %d produtos atingido.\n", MAX_PRODUTOS);
        return;
    }

    /* Codigo: positivo e sem repeticao (0 cancela). */
    while (1) {
        codigo = lerInteiroNoIntervalo("Codigo (0 para cancelar): ", 0, CODIGO_MAXIMO);
        if (codigo == 0) {
            mostrarAviso("Cadastro cancelado.");
            return;
        }
        if (buscarIndicePorCodigo(codigo) != -1) {
            printf("[ERRO] Ja existe um produto com o codigo %d.\n", codigo);
        } else {
            break;
        }
    }
    novo.codigo = codigo;

    lerTexto("Nome (ate 30 caracteres): ", novo.nome, TAM_NOME);
    novo.preco = arredondarCentavos(
        lerDecimalNoIntervalo("Preco de venda (R$): ", 0.01, PRECO_MAXIMO));
    novo.quantidade = lerInteiroNoIntervalo("Quantidade inicial: ", 0, ESTOQUE_MAXIMO);
    novo.quantidadeVendida = 0;

    produtos[totalProdutos] = novo;
    totalProdutos++;

    mostrarSucesso("Produto cadastrado com sucesso!");
    exibirProduto(&novo);
    if (estoqueBaixo(&novo)) {
        mostrarAviso("Produto cadastrado com estoque baixo.");
    }
}

/* Opcao 2: soma uma quantidade recebida ao estoque de um produto. */
void darEntradaEstoque(void) {
    Produto *produto;
    int quantidade;
    int espacoDisponivel;

    exibirTitulo("ENTRADA EM ESTOQUE");

    if (totalProdutos == 0) {
        mostrarAviso("Nenhum produto cadastrado.");
        return;
    }

    produto = lerProdutoExistente("Codigo do produto (0 para cancelar): ");
    if (produto == NULL) {
        mostrarAviso("Operacao cancelada.");
        return;
    }

    printf("Produto: %s | Estoque atual: %d\n", produto->nome, produto->quantidade);

    espacoDisponivel = ESTOQUE_MAXIMO - produto->quantidade;
    if (espacoDisponivel <= 0) {
        printf("[ERRO] Estoque ja esta no limite de %d unidades.\n", ESTOQUE_MAXIMO);
        return;
    }

    quantidade = lerInteiroNoIntervalo("Quantidade recebida: ", 1, espacoDisponivel);
    produto->quantidade += quantidade;

    printf("[OK] Entrada registrada. Novo estoque de %s: %d\n",
           produto->nome, produto->quantidade);
}

/* Opcao 3: lista todos os produtos e destaca os de estoque baixo. */
void listarEstoque(void) {
    int i;
    int totalUnidades = 0;
    int qtdEstoqueBaixo = 0;
    double valorEmEstoque = 0.0;

    exibirTitulo("ESTOQUE");

    if (totalProdutos == 0) {
        mostrarAviso("Nenhum produto cadastrado.");
        return;
    }

    printf("%-8s %-30s %10s %6s\n", "CODIGO", "NOME", "PRECO", "QTD");
    imprimirLinha('-', 64);

    for (i = 0; i < totalProdutos; i++) {
        printf("%-8d %-30s %10.2f %6d",
               produtos[i].codigo, produtos[i].nome,
               produtos[i].preco, produtos[i].quantidade);

        if (estoqueBaixo(&produtos[i])) {
            printf("  << BAIXO");
            qtdEstoqueBaixo++;
        }
        printf("\n");

        totalUnidades += produtos[i].quantidade;
        valorEmEstoque += produtos[i].preco * produtos[i].quantidade;
    }

    imprimirLinha('-', 64);
    printf("Produtos cadastrados: %d de %d\n", totalProdutos, MAX_PRODUTOS);
    printf("Unidades em estoque : %d\n", totalUnidades);
    printf("Valor em estoque    : R$ %.2f\n", valorEmEstoque);

    if (qtdEstoqueBaixo > 0) {
        printf("[AVISO] %d produto(s) com estoque abaixo de %d unidades. Providenciar reposicao!\n",
               qtdEstoqueBaixo, ESTOQUE_MINIMO);
    }
}

/* Opcao 4: busca um produto pelo codigo e exibe seus dados. */
void consultarProduto(void) {
    Produto *produto;

    exibirTitulo("CONSULTAR PRODUTO");

    if (totalProdutos == 0) {
        mostrarAviso("Nenhum produto cadastrado.");
        return;
    }

    produto = lerProdutoExistente("Codigo do produto (0 para cancelar): ");
    if (produto == NULL) {
        mostrarAviso("Consulta cancelada.");
        return;
    }

    exibirProduto(produto);
}
