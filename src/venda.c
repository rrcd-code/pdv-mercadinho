/*
 * venda.c
 * Fluxo de uma compra:
 *   1. adicionar/remover itens no carrinho (validando o estoque);
 *   2. finalizar: desconto opcional, forma de pagamento e troco;
 *   3. dar baixa no estoque e registrar a venda no relatorio do dia.
 * O estoque so e alterado depois que o pagamento e concluido.
 */
#include <stdio.h>

#include "venda.h"
#include "estoque.h"
#include "pagamento.h"
#include "relatorio.h"
#include "interface.h"
#include "utils.h"
#include "config.h"

/* Opcoes do menu da venda */
#define VENDA_CANCELAR   0
#define VENDA_ADICIONAR  1
#define VENDA_REMOVER    2
#define VENDA_VER        3
#define VENDA_FINALIZAR  4

static void iniciarCarrinho(Carrinho *carrinho) {
    carrinho->totalItens = 0;
}

/* Procura um produto no carrinho. Retorna a posicao ou -1. */
static int buscarItemNoCarrinho(const Carrinho *carrinho, int codigo) {
    int i;
    for (i = 0; i < carrinho->totalItens; i++) {
        if (carrinho->itens[i].produto->codigo == codigo) {
            return i;
        }
    }
    return -1;
}

static double calcularTotal(const Carrinho *carrinho) {
    double total = 0.0;
    int i;
    for (i = 0; i < carrinho->totalItens; i++) {
        total += carrinho->itens[i].subtotal;
    }
    return total;
}

static int contarUnidades(const Carrinho *carrinho) {
    int unidades = 0;
    int i;
    for (i = 0; i < carrinho->totalItens; i++) {
        unidades += carrinho->itens[i].quantidade;
    }
    return unidades;
}

static void exibirCarrinho(const Carrinho *carrinho) {
    int i;
    const ItemCarrinho *item;

    if (carrinho->totalItens == 0) {
        mostrarAviso("Carrinho vazio.");
        return;
    }

    printf("\n%-3s %-8s %-24s %5s %10s %10s\n", "#", "CODIGO", "PRODUTO", "QTD", "UNIT.", "SUBTOTAL");
    imprimirLinha('-', 64);
    for (i = 0; i < carrinho->totalItens; i++) {
        item = &carrinho->itens[i];
        printf("%-3d %-8d %-24.24s %5d %10.2f %10.2f\n",
               i + 1, item->produto->codigo, item->produto->nome,
               item->quantidade, item->produto->preco, item->subtotal);
    }
    imprimirLinha('-', 64);
    printf("Itens: %d | Unidades: %d | TOTAL: R$ %.2f\n",
           carrinho->totalItens, contarUnidades(carrinho), calcularTotal(carrinho));
}

/* Adiciona um produto ao carrinho, validando o estoque disponivel. */
static void adicionarItem(Carrinho *carrinho) {
    Produto *produto;
    ItemCarrinho *item;
    int posicao;
    int jaNoCarrinho;
    int disponivel;
    int quantidade;

    produto = lerProdutoExistente("Codigo do produto (0 para voltar): ");
    if (produto == NULL) {
        return;
    }

    posicao = buscarItemNoCarrinho(carrinho, produto->codigo);
    if (posicao == -1 && carrinho->totalItens >= MAX_ITENS_VENDA) {
        printf("[ERRO] Limite de %d itens diferentes por venda atingido.\n", MAX_ITENS_VENDA);
        return;
    }

    /* O que ja esta no carrinho tambem "reserva" o estoque. */
    jaNoCarrinho = (posicao == -1) ? 0 : carrinho->itens[posicao].quantidade;
    disponivel = produto->quantidade - jaNoCarrinho;

    printf("Produto: %s | R$ %.2f | Disponivel: %d\n", produto->nome, produto->preco, disponivel);
    if (disponivel <= 0) {
        mostrarErro("Estoque insuficiente! Nao ha unidades disponiveis deste produto.");
        return;
    }

    while (1) {
        quantidade = lerInteiroNoIntervalo("Quantidade (0 para voltar): ", 0, ESTOQUE_MAXIMO);
        if (quantidade == 0) {
            return;
        }
        if (quantidade > disponivel) {
            printf("[ERRO] Estoque insuficiente! Solicitado: %d | Disponivel: %d\n",
                   quantidade, disponivel);
        } else {
            break;
        }
    }

    if (posicao == -1) {
        /* Produto novo no carrinho: ocupa a proxima posicao do vetor. */
        posicao = carrinho->totalItens;
        carrinho->itens[posicao].produto = produto;
        carrinho->itens[posicao].quantidade = 0;
        carrinho->totalItens++;
    }

    item = &carrinho->itens[posicao];
    item->quantidade += quantidade;
    item->subtotal = arredondarCentavos(item->quantidade * produto->preco);

    printf("[OK] %d x %s adicionado(s). Subtotal do item: R$ %.2f | Total da compra: R$ %.2f\n",
           quantidade, produto->nome, item->subtotal, calcularTotal(carrinho));
}

/* Remove um item do carrinho deslocando os seguintes para a esquerda. */
static void removerItem(Carrinho *carrinho) {
    int codigo;
    int posicao;
    int i;

    if (carrinho->totalItens == 0) {
        mostrarAviso("Carrinho vazio.");
        return;
    }

    exibirCarrinho(carrinho);
    codigo = lerInteiroNoIntervalo("Codigo do produto a remover (0 para voltar): ", 0, CODIGO_MAXIMO);
    if (codigo == 0) {
        return;
    }

    posicao = buscarItemNoCarrinho(carrinho, codigo);
    if (posicao == -1) {
        printf("[ERRO] O codigo %d nao esta no carrinho.\n", codigo);
        return;
    }

    printf("[OK] %s removido do carrinho.\n", carrinho->itens[posicao].produto->nome);
    for (i = posicao; i < carrinho->totalItens - 1; i++) {
        carrinho->itens[i] = carrinho->itens[i + 1];
    }
    carrinho->totalItens--;
}

/* Pergunta se havera desconto e devolve o percentual escolhido (0 se nao). */
static double lerDesconto(void) {
    char mensagem[64];

    if (!confirmar("Aplicar desconto?")) {
        return 0.0;
    }
    sprintf(mensagem, "Percentual de desconto (0 a %.0f%%): ", DESCONTO_MAXIMO);
    return lerDecimalNoIntervalo(mensagem, 0.0, DESCONTO_MAXIMO);
}

/* Subtrai do estoque as quantidades vendidas. */
static void darBaixaNoEstoque(Carrinho *carrinho) {
    int i;
    for (i = 0; i < carrinho->totalItens; i++) {
        carrinho->itens[i].produto->quantidade -= carrinho->itens[i].quantidade;
        carrinho->itens[i].produto->quantidadeVendida += carrinho->itens[i].quantidade;
    }
}

/* Extra: avisa quais produtos vendidos ficaram com estoque baixo. */
static void alertarReposicao(const Carrinho *carrinho) {
    int i;
    const Produto *produto;

    for (i = 0; i < carrinho->totalItens; i++) {
        produto = carrinho->itens[i].produto;
        if (estoqueBaixo(produto)) {
            printf("[REPOSICAO] %s (cod. %d) esta com apenas %d unidade(s).\n",
                   produto->nome, produto->codigo, produto->quantidade);
        }
    }
}

static void imprimirCupom(const Carrinho *carrinho, double subtotal, double percentualDesconto,
                          double total, FormaPagamento forma, double valorPago, double troco) {
    exibirTitulo("CUPOM NAO FISCAL");
    exibirCarrinho(carrinho);
    printf("Subtotal ...........: R$ %10.2f\n", subtotal);
    if (percentualDesconto > 0.0) {
        printf("Desconto (%5.2f%%) ..: R$ %10.2f\n", percentualDesconto, subtotal - total);
    }
    printf("TOTAL A PAGAR ......: R$ %10.2f\n", total);
    printf("Forma de pagamento .: %s\n", nomeFormaPagamento(forma));
    printf("Valor pago .........: R$ %10.2f\n", valorPago);
    printf("Troco ..............: R$ %10.2f\n", troco);
    imprimirLinha('=', 64);
    printf("Obrigado pela preferencia!\n");
}

/*
 * Tenta finalizar a compra. Retorna 1 se a venda foi concluida
 * ou 0 se o usuario voltou ao carrinho.
 */
static int finalizarVenda(Carrinho *carrinho) {
    double subtotal;
    double percentualDesconto;
    double total;
    double valorPago;
    double troco;
    FormaPagamento forma;

    if (carrinho->totalItens == 0) {
        mostrarErro("Adicione pelo menos um item antes de finalizar.");
        return 0;
    }

    exibirCarrinho(carrinho);
    subtotal = calcularTotal(carrinho);
    percentualDesconto = lerDesconto();
    total = arredondarCentavos(subtotal * (1.0 - percentualDesconto / 100.0));

    if (percentualDesconto > 0.0) {
        printf("Desconto de %.2f%%: R$ %.2f -> R$ %.2f\n", percentualDesconto, subtotal, total);
    }
    printf("TOTAL A PAGAR: R$ %.2f\n", total);

    if (!receberPagamento(total, &forma, &valorPago, &troco)) {
        mostrarAviso("Pagamento nao concluido. Voltando ao carrinho.");
        return 0;
    }

    darBaixaNoEstoque(carrinho);
    registrarVenda(total, subtotal - total, contarUnidades(carrinho), forma);
    imprimirCupom(carrinho, subtotal, percentualDesconto, total, forma, valorPago, troco);
    alertarReposicao(carrinho);
    return 1;
}

/* Opcao 5: abre uma compra e controla o menu do carrinho. */
void realizarVenda(void) {
    Carrinho carrinho;
    int opcao;

    exibirTitulo("NOVA VENDA");

    if (quantidadeProdutos() == 0) {
        mostrarAviso("Nenhum produto cadastrado. Cadastre produtos antes de vender.");
        return;
    }

    iniciarCarrinho(&carrinho);

    while (1) {
        printf("\n--- Carrinho: %d item(ns) | Total: R$ %.2f ---\n",
               carrinho.totalItens, calcularTotal(&carrinho));
        printf("  %d) Adicionar item\n", VENDA_ADICIONAR);
        printf("  %d) Remover item\n", VENDA_REMOVER);
        printf("  %d) Ver carrinho\n", VENDA_VER);
        printf("  %d) Finalizar compra\n", VENDA_FINALIZAR);
        printf("  %d) Cancelar venda\n", VENDA_CANCELAR);

        opcao = lerInteiroNoIntervalo("Opcao: ", VENDA_CANCELAR, VENDA_FINALIZAR);

        switch (opcao) {
            case VENDA_ADICIONAR:
                adicionarItem(&carrinho);
                break;
            case VENDA_REMOVER:
                removerItem(&carrinho);
                break;
            case VENDA_VER:
                exibirCarrinho(&carrinho);
                break;
            case VENDA_FINALIZAR:
                if (finalizarVenda(&carrinho)) {
                    return;
                }
                break;
            case VENDA_CANCELAR:
                if (carrinho.totalItens == 0 || confirmar("Deseja realmente cancelar a venda?")) {
                    mostrarAviso("Venda cancelada. Nenhum estoque foi alterado.");
                    return;
                }
                break;
        }
    }
}
