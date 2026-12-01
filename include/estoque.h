/*
 * estoque.h
 * Modulo de estoque: guarda o vetor de produtos e oferece as operacoes
 * de cadastro, entrada, listagem e consulta.
 */
#ifndef ESTOQUE_H
#define ESTOQUE_H

#include "produto.h"

/* Opcoes do menu principal */
void cadastrarProduto(void);
void darEntradaEstoque(void);
void listarEstoque(void);
void consultarProduto(void);

/* Funcoes auxiliares usadas pelos outros modulos */
int      quantidadeProdutos(void);
int      buscarIndicePorCodigo(int codigo);
Produto *buscarProdutoPorCodigo(int codigo);
Produto *obterProdutoPorIndice(int indice);
Produto *lerProdutoExistente(const char *mensagem);
int      estoqueBaixo(const Produto *produto);
void     exibirProduto(const Produto *produto);

#endif
