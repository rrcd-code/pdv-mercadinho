/*
 * relatorio.h
 * Acumula os dados das vendas concluidas e exibe o relatorio do dia.
 */
#ifndef RELATORIO_H
#define RELATORIO_H

#include "pagamento.h"

typedef struct {
    int    quantidadeVendas;
    int    unidadesVendidas;
    double totalArrecadado;
    double totalDescontos;
    int    vendasPorForma[QTD_FORMAS_PAGAMENTO + 1];  /* indice = FormaPagamento */
    double valorPorForma[QTD_FORMAS_PAGAMENTO + 1];
} ResumoDia;

void registrarVenda(double total, double desconto, int unidades, FormaPagamento forma);
void exibirRelatorioDia(void);

#endif
