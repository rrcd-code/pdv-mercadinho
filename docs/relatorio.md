# Relatório — PDV de Mercadinho em C

**Disciplina:** Programação Imperativa e Funcional (PIF) — CESAR School, 2026.2
**Docente:** Prof. Danilo Farias Soares da Silva
**Repositório:** https://github.com/rrcd-code/pdv-mercadinho

> Modelo do relatório entregável (1 a 2 páginas). Preencha os campos marcados e exporte para PDF.

## 1. Integrantes e papéis

| Integrante | Papel |
|------------|-------|
| Rhaldney Robert Chaves Diniz | Módulo de estoque (cadastro, entrada, listagem, consulta) |
| _Nome 2_ | Módulo de venda (carrinho e baixa no estoque) |
| _Nome 3_ | Pagamento e relatório do dia |
| _Nome 4_ | Validação de entradas (utils) e interface |
| _Nome 5_ | Testes e roteiro de demonstração |
| _Nome 6_ | Integração, documentação e relatório |

## 2. Como compilar e usar

Requisito: GCC (MinGW no Windows).

- Windows: `build.bat` e depois `build\pdv.exe`
- Linux/macOS: `make` e depois `./build/pdv`
- Manual: `gcc -std=c99 -Wall -Iinclude src/*.c -o build/pdv`
- Testes: `make test`

Uso: o menu principal se repete até a opção 7. Cadastre produtos (1), confira o estoque (3), realize vendas (5) adicionando itens ao carrinho e finalizando com a forma de pagamento, e consulte o relatório do dia (6). Digitar 0 em perguntas de código/quantidade cancela a operação.

## 3. Decisões de projeto

- **Modularização em 7 arquivos `.c`** com cabeçalhos em `include/`: cada opção do menu é uma função, e funções auxiliares (busca por código, leitura validada) são reutilizadas.
- **`struct Produto`** armazenada em um vetor de 50 posições; **`struct ItemCarrinho`** e **`struct Carrinho`** representam a venda (até 20 itens).
- **Ponteiros (bônus):** o carrinho guarda ponteiros para os produtos do estoque; funções recebem `Carrinho *` e devolvem troco/valor pago por referência.
- **Estoque só é alterado após o pagamento**, e itens no carrinho reservam unidades para impedir venda acima do estoque.
- **Entradas lidas com `fgets` + `strtol`/`strtod`**, repetindo a pergunta até o valor ser válido.
- **Extras:** formas de pagamento (dinheiro, débito, crédito, PIX), desconto percentual, alerta de reposição, remoção de itens e cancelamento de venda.

## 4. Dificuldades encontradas

- _Ex.: o `scanf("%d")` entrava em laço infinito ao digitar letras; resolvemos lendo a linha com `fgets` e convertendo com `strtol`._
- _Ex.: imprecisão de `double` ao comparar valor pago e total; usamos arredondamento para centavos e uma tolerância de meio centavo._
- _Ex.: impedir que o mesmo produto adicionado duas vezes ultrapassasse o estoque._
- _(Completar com as dificuldades reais do grupo.)_

## 5. Testes

Sete casos de teste documentados em `docs/roteiro-testes.md`, incluindo os erros exigidos: estoque insuficiente (caso 4), código inexistente (casos 3 e 6) e valor pago menor que o total (caso 5). Todos rodam automaticamente com `make test`.
