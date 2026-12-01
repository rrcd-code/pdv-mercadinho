/*
 * venda.h
 * Modulo de venda: carrinho de compras, desconto, pagamento e baixa no estoque.
 */
#ifndef VENDA_H
#define VENDA_H

#include "produto.h"
#include "config.h"

/* Um item do carrinho aponta para o produto que esta no vetor do estoque. */
typedef struct {
    Produto *produto;
    int      quantidade;
    double   subtotal;
} ItemCarrinho;

typedef struct {
    ItemCarrinho itens[MAX_ITENS_VENDA];
    int          totalItens;
} Carrinho;

void realizarVenda(void);

#endif
