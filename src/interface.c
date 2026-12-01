/*
 * interface.c
 * Tudo que e "visual" e comum a varias telas fica aqui.
 * Os textos nao usam acentos para aparecerem corretamente em qualquer terminal.
 */
#include <stdio.h>
#include <string.h>

#include "interface.h"

#define LARGURA_TELA 64

void imprimirLinha(char caractere, int tamanho) {
    int i;
    for (i = 0; i < tamanho; i++) {
        putchar(caractere);
    }
    putchar('\n');
}

/* Exibe um titulo centralizado entre duas linhas. */
void exibirTitulo(const char *titulo) {
    int espacos = (LARGURA_TELA - (int) strlen(titulo)) / 2;

    printf("\n");
    imprimirLinha('=', LARGURA_TELA);
    printf("%*s%s\n", espacos > 0 ? espacos : 0, "", titulo);
    imprimirLinha('=', LARGURA_TELA);
}

void exibirBoasVindas(void) {
    exibirTitulo("PDV MERCADINHO - Ponto de Venda");
    printf("Dados mantidos apenas em memoria durante a execucao.\n");
}

void exibirMenuPrincipal(void) {
    exibirTitulo("MENU PRINCIPAL");
    printf("  %d) Cadastrar produto\n", OPCAO_CADASTRAR);
    printf("  %d) Dar entrada em estoque\n", OPCAO_ENTRADA_ESTOQUE);
    printf("  %d) Listar estoque\n", OPCAO_LISTAR_ESTOQUE);
    printf("  %d) Consultar produto\n", OPCAO_CONSULTAR);
    printf("  %d) Realizar venda\n", OPCAO_VENDA);
    printf("  %d) Relatorio do dia\n", OPCAO_RELATORIO);
    printf("  %d) Sair\n", OPCAO_SAIR);
    imprimirLinha('-', LARGURA_TELA);
}

void mostrarErro(const char *mensagem) {
    printf("[ERRO] %s\n", mensagem);
}

void mostrarSucesso(const char *mensagem) {
    printf("[OK] %s\n", mensagem);
}

void mostrarAviso(const char *mensagem) {
    printf("[AVISO] %s\n", mensagem);
}
