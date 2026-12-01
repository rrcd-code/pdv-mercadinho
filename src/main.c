/*
 * main.c
 * Ponto de entrada do PDV Mercadinho.
 * Exibe o menu principal em repeticao ate o usuario escolher "Sair".
 */
#include <stdio.h>

#include "interface.h"
#include "estoque.h"
#include "venda.h"
#include "relatorio.h"
#include "utils.h"

int main(void) {
    int opcao;

    exibirBoasVindas();

    do {
        exibirMenuPrincipal();
        opcao = lerInteiroNoIntervalo("Escolha uma opcao: ", OPCAO_CADASTRAR, OPCAO_SAIR);

        switch (opcao) {
            case OPCAO_CADASTRAR:
                cadastrarProduto();
                break;
            case OPCAO_ENTRADA_ESTOQUE:
                darEntradaEstoque();
                break;
            case OPCAO_LISTAR_ESTOQUE:
                listarEstoque();
                break;
            case OPCAO_CONSULTAR:
                consultarProduto();
                break;
            case OPCAO_VENDA:
                realizarVenda();
                break;
            case OPCAO_RELATORIO:
                exibirRelatorioDia();
                break;
            case OPCAO_SAIR:
                printf("\nEncerrando o PDV. Os dados em memoria serao descartados. Ate logo!\n");
                break;
        }
    } while (opcao != OPCAO_SAIR);

    return 0;
}
