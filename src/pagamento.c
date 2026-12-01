/*
 * pagamento.c
 * Escolha da forma de pagamento e calculo do troco.
 * Os resultados sao devolvidos por ponteiros (passagem por referencia).
 */
#include <stdio.h>

#include "pagamento.h"
#include "interface.h"
#include "utils.h"
#include "config.h"

const char *nomeFormaPagamento(FormaPagamento forma) {
    switch (forma) {
        case PAGAMENTO_DINHEIRO: return "Dinheiro";
        case PAGAMENTO_DEBITO:   return "Cartao de debito";
        case PAGAMENTO_CREDITO:  return "Cartao de credito";
        case PAGAMENTO_PIX:      return "PIX";
    }
    return "Desconhecida";
}

/*
 * Recebe o pagamento de uma compra de valor 'total'.
 * Retorna 1 se o pagamento foi concluido ou 0 se o usuario cancelou.
 * Em caso de sucesso, preenche *forma, *valorPago e *troco.
 */
int receberPagamento(double total, FormaPagamento *forma, double *valorPago, double *troco) {
    int opcao;
    double valor;

    printf("\nFormas de pagamento:\n");
    for (opcao = 1; opcao <= QTD_FORMAS_PAGAMENTO; opcao++) {
        printf("  %d) %s\n", opcao, nomeFormaPagamento((FormaPagamento) opcao));
    }
    printf("  0) Voltar ao carrinho\n");

    opcao = lerInteiroNoIntervalo("Forma de pagamento: ", 0, QTD_FORMAS_PAGAMENTO);
    if (opcao == 0) {
        return 0;
    }
    *forma = (FormaPagamento) opcao;

    /* Cartao e PIX: o valor cobrado e exatamente o total, sem troco. */
    if (*forma != PAGAMENTO_DINHEIRO) {
        *valorPago = total;
        *troco = 0.0;
        printf("[OK] Pagamento de R$ %.2f aprovado (%s).\n", total, nomeFormaPagamento(*forma));
        return 1;
    }

    /* Dinheiro: repete ate o valor pago cobrir o total. */
    while (1) {
        valor = arredondarCentavos(
            lerDecimalNoIntervalo("Valor pago em dinheiro (0 para voltar): R$ ", 0.0, 1000000.0));
        if (valor == 0.0) {
            return 0;
        }
        /* Tolerancia de meio centavo para evitar erros de arredondamento. */
        if (valor + 0.005 < total) {
            printf("[ERRO] Valor insuficiente! Total: R$ %.2f | Faltam: R$ %.2f\n",
                   total, total - valor);
        } else {
            break;
        }
    }

    *valorPago = valor;
    *troco = arredondarCentavos(valor - total);
    if (*troco < 0.0) {
        *troco = 0.0;
    }
    return 1;
}
