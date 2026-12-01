/*
 * relatorio.c
 * Mantem o resumo das vendas do dia (somente em memoria).
 */
#include <stdio.h>

#include "relatorio.h"
#include "estoque.h"
#include "interface.h"

/* Variavel static global: o C inicializa todos os campos com zero. */
static ResumoDia resumo;

/* Chamada pelo modulo de venda sempre que uma compra e concluida. */
void registrarVenda(double total, double desconto, int unidades, FormaPagamento forma) {
    resumo.quantidadeVendas++;
    resumo.unidadesVendidas += unidades;
    resumo.totalArrecadado += total;
    resumo.totalDescontos += desconto;
    resumo.vendasPorForma[forma]++;
    resumo.valorPorForma[forma] += total;
}

/* Mostra o(s) produto(s) com mais unidades vendidas (considera empates). */
static void exibirMaisVendido(void) {
    int i;
    int maiorQuantidade = 0;
    Produto *produto;

    for (i = 0; i < quantidadeProdutos(); i++) {
        produto = obterProdutoPorIndice(i);
        if (produto->quantidadeVendida > maiorQuantidade) {
            maiorQuantidade = produto->quantidadeVendida;
        }
    }

    if (maiorQuantidade == 0) {
        printf("Produto mais vendido ....: nenhum\n");
        return;
    }

    printf("Produto mais vendido ....:\n");
    for (i = 0; i < quantidadeProdutos(); i++) {
        produto = obterProdutoPorIndice(i);
        if (produto->quantidadeVendida == maiorQuantidade) {
            printf("   - %s (cod. %d): %d unidade(s)\n",
                   produto->nome, produto->codigo, produto->quantidadeVendida);
        }
    }
}

/* Opcao 6: relatorio do dia. */
void exibirRelatorioDia(void) {
    int forma;

    exibirTitulo("RELATORIO DO DIA");

    printf("Vendas realizadas .......: %d\n", resumo.quantidadeVendas);
    printf("Unidades vendidas .......: %d\n", resumo.unidadesVendidas);
    printf("Total arrecadado ........: R$ %.2f\n", resumo.totalArrecadado);

    if (resumo.quantidadeVendas == 0) {
        mostrarAviso("Nenhuma venda realizada ate o momento.");
        return;
    }

    printf("Ticket medio ............: R$ %.2f\n",
           resumo.totalArrecadado / resumo.quantidadeVendas);
    printf("Descontos concedidos ....: R$ %.2f\n", resumo.totalDescontos);
    exibirMaisVendido();

    printf("\nPor forma de pagamento:\n");
    for (forma = 1; forma <= QTD_FORMAS_PAGAMENTO; forma++) {
        printf("   %-18s %3d venda(s)   R$ %10.2f\n",
               nomeFormaPagamento((FormaPagamento) forma),
               resumo.vendasPorForma[forma], resumo.valorPorForma[forma]);
    }
}
