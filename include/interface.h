/*
 * interface.h
 * Funcoes de exibicao: menus, titulos e mensagens padronizadas.
 */
#ifndef INTERFACE_H
#define INTERFACE_H

/* Opcoes do menu principal. */
typedef enum {
    OPCAO_CADASTRAR = 1,
    OPCAO_ENTRADA_ESTOQUE,
    OPCAO_LISTAR_ESTOQUE,
    OPCAO_CONSULTAR,
    OPCAO_VENDA,
    OPCAO_RELATORIO,
    OPCAO_SAIR
} OpcaoMenu;

void exibirBoasVindas(void);
void exibirMenuPrincipal(void);
void exibirTitulo(const char *titulo);
void imprimirLinha(char caractere, int tamanho);
void mostrarErro(const char *mensagem);
void mostrarSucesso(const char *mensagem);
void mostrarAviso(const char *mensagem);

#endif
