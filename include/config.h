/*
 * config.h
 * Constantes globais do sistema (limites dos vetores e regras de negocio).
 * Alterar um valor aqui reflete em todo o programa.
 */
#ifndef CONFIG_H
#define CONFIG_H

#define MAX_PRODUTOS      50       /* capacidade do vetor de produtos          */
#define MAX_ITENS_VENDA   20       /* itens distintos por venda (carrinho)     */
#define TAM_NOME          31       /* 30 caracteres + '\0'                     */
#define TAM_ENTRADA       128      /* buffer usado para ler linhas do teclado  */

#define ESTOQUE_MINIMO    5        /* abaixo disso o estoque e considerado baixo */
#define ESTOQUE_MAXIMO    100000   /* limite por produto (evita estouro de int)  */
#define CODIGO_MAXIMO     999999   /* maior codigo de produto aceito             */
#define PRECO_MAXIMO      100000.0 /* maior preco unitario aceito                */
#define DESCONTO_MAXIMO   50.0     /* desconto maximo permitido, em %            */

#endif
