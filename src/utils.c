/*
 * utils.c
 * Leitura segura do teclado: usamos fgets (le a linha inteira) e depois
 * convertemos o texto. Assim, entradas como "abc" ou "12x" sao rejeitadas
 * sem travar o programa, o que aconteceria com scanf("%d").
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#include "utils.h"
#include "interface.h"
#include "config.h"

/* Remove espacos (e o '\r' de arquivos do Windows) do inicio e do fim. */
static void removerEspacos(char *texto) {
    int inicio = 0;
    int fim = (int) strlen(texto) - 1;
    int i;

    while (texto[inicio] != '\0' && isspace((unsigned char) texto[inicio])) {
        inicio++;
    }
    while (fim >= inicio && isspace((unsigned char) texto[fim])) {
        fim--;
    }
    for (i = 0; inicio + i <= fim; i++) {
        texto[i] = texto[inicio + i];
    }
    texto[i] = '\0';
}

/* Le uma linha do teclado. Se a entrada acabar (EOF), encerra o programa. */
void lerLinha(char *destino, int tamanho) {
    size_t comprimento;

    if (fgets(destino, tamanho, stdin) == NULL) {
        printf("\n\nFim da entrada de dados. Encerrando o sistema.\n");
        exit(0);
    }

    comprimento = strlen(destino);
    if (comprimento > 0 && destino[comprimento - 1] == '\n') {
        destino[comprimento - 1] = '\0';
    } else {
        /* A linha era maior que o buffer: descarta o restante. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }

    /* Remove o BOM UTF-8 (bytes EF BB BF) que o PowerShell envia no inicio
       quando a entrada vem de um pipe (Get-Content arquivo | pdv.exe). */
    if ((unsigned char) destino[0] == 0xEF && (unsigned char) destino[1] == 0xBB &&
        (unsigned char) destino[2] == 0xBF) {
        memmove(destino, destino + 3, strlen(destino + 3) + 1);
    }
    removerEspacos(destino);
}

/* Converte texto em int. Retorna 1 se deu certo e 0 se o texto for invalido. */
int converterInteiro(const char *texto, int *valor) {
    char *fim;
    long numero;

    if (texto[0] == '\0') {
        return 0;
    }
    errno = 0;
    numero = strtol(texto, &fim, 10);
    if (*fim != '\0' || errno == ERANGE || numero > INT_MAX || numero < INT_MIN) {
        return 0;
    }
    *valor = (int) numero;
    return 1;
}

/* Converte texto em double. Aceita virgula ou ponto como separador decimal. */
int converterDecimal(const char *texto, double *valor) {
    char copia[TAM_ENTRADA];
    char *fim;
    double numero;
    int i;

    if (texto[0] == '\0') {
        return 0;
    }
    strncpy(copia, texto, TAM_ENTRADA - 1);
    copia[TAM_ENTRADA - 1] = '\0';
    for (i = 0; copia[i] != '\0'; i++) {
        if (copia[i] == ',') {
            copia[i] = '.';
        }
    }

    numero = strtod(copia, &fim);
    /* A comparacao abaixo tambem rejeita "nan" e "inf". */
    if (*fim != '\0' || !(numero >= -1e9 && numero <= 1e9)) {
        return 0;
    }
    *valor = numero;
    return 1;
}

/* Pede um inteiro ate que seja valido e esteja entre minimo e maximo. */
int lerInteiroNoIntervalo(const char *mensagem, int minimo, int maximo) {
    char entrada[TAM_ENTRADA];
    int valor;

    while (1) {
        printf("%s", mensagem);
        lerLinha(entrada, TAM_ENTRADA);

        if (!converterInteiro(entrada, &valor)) {
            mostrarErro("Digite um numero inteiro valido.");
        } else if (valor < minimo || valor > maximo) {
            printf("[ERRO] O valor deve estar entre %d e %d.\n", minimo, maximo);
        } else {
            return valor;
        }
    }
}

/* Pede um numero decimal ate que seja valido e esteja no intervalo. */
double lerDecimalNoIntervalo(const char *mensagem, double minimo, double maximo) {
    char entrada[TAM_ENTRADA];
    double valor;

    while (1) {
        printf("%s", mensagem);
        lerLinha(entrada, TAM_ENTRADA);

        if (!converterDecimal(entrada, &valor)) {
            mostrarErro("Digite um numero valido (ex.: 4.50 ou 4,50).");
        } else if (valor < minimo || valor > maximo) {
            printf("[ERRO] O valor deve estar entre %.2f e %.2f.\n", minimo, maximo);
        } else {
            return valor;
        }
    }
}

/* Pede um texto nao vazio com no maximo (tamanhoMaximo - 1) caracteres. */
void lerTexto(const char *mensagem, char *destino, int tamanhoMaximo) {
    char entrada[TAM_ENTRADA];

    while (1) {
        printf("%s", mensagem);
        lerLinha(entrada, TAM_ENTRADA);

        if (entrada[0] == '\0') {
            mostrarErro("O texto nao pode ficar vazio.");
        } else if ((int) strlen(entrada) > tamanhoMaximo - 1) {
            printf("[ERRO] Maximo de %d caracteres.\n", tamanhoMaximo - 1);
        } else {
            strcpy(destino, entrada);
            return;
        }
    }
}

/* Pergunta sim/nao. Retorna 1 para "s" e 0 para "n". */
int confirmar(const char *mensagem) {
    char entrada[TAM_ENTRADA];

    while (1) {
        printf("%s (s/n): ", mensagem);
        lerLinha(entrada, TAM_ENTRADA);

        if (entrada[1] == '\0' && (entrada[0] == 's' || entrada[0] == 'S')) {
            return 1;
        }
        if (entrada[1] == '\0' && (entrada[0] == 'n' || entrada[0] == 'N')) {
            return 0;
        }
        mostrarErro("Responda apenas com 's' ou 'n'.");
    }
}

/* Arredonda um valor monetario positivo para 2 casas decimais. */
double arredondarCentavos(double valor) {
    return (long) (valor * 100.0 + 0.5) / 100.0;
}
