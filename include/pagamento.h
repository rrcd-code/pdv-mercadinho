/*
 * pagamento.h
 * Formas de pagamento aceitas e recebimento do valor da compra.
 */
#ifndef PAGAMENTO_H
#define PAGAMENTO_H

typedef enum {
    PAGAMENTO_DINHEIRO = 1,
    PAGAMENTO_DEBITO,
    PAGAMENTO_CREDITO,
    PAGAMENTO_PIX
} FormaPagamento;

#define QTD_FORMAS_PAGAMENTO 4

const char *nomeFormaPagamento(FormaPagamento forma);
int receberPagamento(double total, FormaPagamento *forma, double *valorPago, double *troco);

#endif
