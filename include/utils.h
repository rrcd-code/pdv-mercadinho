/*
 * utils.h
 * Funcoes auxiliares de leitura e validacao de entradas do teclado.
 * Toda leitura do programa passa por aqui: cada funcao repete a pergunta
 * ate o usuario digitar um valor valido.
 */
#ifndef UTILS_H
#define UTILS_H

void   lerLinha(char *destino, int tamanho);
int    converterInteiro(const char *texto, int *valor);
int    converterDecimal(const char *texto, double *valor);

int    lerInteiroNoIntervalo(const char *mensagem, int minimo, int maximo);
double lerDecimalNoIntervalo(const char *mensagem, double minimo, double maximo);
void   lerTexto(const char *mensagem, char *destino, int tamanhoMaximo);
int    confirmar(const char *mensagem);

double arredondarCentavos(double valor);

#endif
