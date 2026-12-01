/*
 * produto.h
 * Definicao da struct que representa um produto do mercadinho.
 */
#ifndef PRODUTO_H
#define PRODUTO_H

#include "config.h"

typedef struct {
    int    codigo;             /* identificador unico (> 0)              */
    char   nome[TAM_NOME];     /* nome com ate 30 caracteres             */
    double preco;              /* preco de venda unitario, em reais      */
    int    quantidade;         /* unidades disponiveis em estoque        */
    int    quantidadeVendida;  /* unidades vendidas no dia (relatorio)   */
} Produto;

#endif
