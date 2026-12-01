# Relatório — PDV de Mercadinho em C

**Disciplina:** Programação Imperativa e Funcional (PIF) — CESAR School, 2026.2
**Docente:** Prof. Danilo Farias Soares da Silva
**Repositório:** https://github.com/rrcd-code/pdv-mercadinho

> Versão em PDF: [relatorio.pdf](relatorio.pdf)

## 1. Integrantes e papéis

| Integrante | Papel |
|------------|-------|
| Rhaldney Robert Chaves Diniz | Desenvolvedor — módulo de estoque (cadastro, entrada, listagem, consulta) |
| Rhaldney Robert Chaves Diniz | Desenvolvedor — módulo de venda (carrinho e baixa no estoque) |
| Rhaldney Robert Chaves Diniz | Desenvolvedor — pagamento e relatório do dia |
| Rhaldney Robert Chaves Diniz | Desenvolvedor — validação de entradas e interface |
| Rhaldney Robert Chaves Diniz | Testes e roteiro de demonstração |
| Rhaldney Robert Chaves Diniz | Integração, documentação e relatório |

## 2. Como compilar e usar

Requisito: GCC (MinGW ou MSYS2 no Windows).

- Windows: `.\build.bat` e depois `.\build\pdv.exe`
- Linux/macOS: `make` e depois `./build/pdv`
- Manual: `gcc -std=c99 -Wall -Iinclude src/*.c -o build/pdv`
- Testes: `make test` (ou `sh tests/executar_testes.sh`)

Uso: o menu principal se repete até a opção 7. Cadastre produtos (1), confira o estoque (3), realize vendas (5) adicionando itens ao carrinho e finalizando com a forma de pagamento, e consulte o relatório do dia (6). Digitar 0 em perguntas de código ou quantidade cancela a operação.

## 3. Decisões de projeto

- **Modularização em 7 arquivos `.c`** com cabeçalhos em `include/`: cada opção do menu é uma função, e funções auxiliares (busca por código, leitura validada) são reutilizadas.
- **`struct Produto`** armazenada em um vetor de 50 posições; **`struct ItemCarrinho`** e **`struct Carrinho`** representam a venda (até 20 itens).
- **Ponteiros (bônus):** o carrinho guarda ponteiros para os produtos do estoque; funções recebem `Carrinho *` e devolvem troco e valor pago por referência.
- **O estoque só é alterado após o pagamento**, e itens no carrinho reservam unidades para impedir venda acima do estoque.
- **Entradas lidas com `fgets` + `strtol`/`strtod`**, repetindo a pergunta até o valor ser válido.
- **Extras:** formas de pagamento (dinheiro, débito, crédito, PIX), desconto percentual, alerta de reposição, remoção de itens e cancelamento de venda.

## 4. Dificuldades encontradas

- **Leitura de números:** o `scanf("%d")` entra em laço infinito quando o usuário digita letras. A solução foi ler a linha inteira com `fgets` e converter com `strtol`/`strtod`, rejeitando entradas como `abc` ou `12x`.
- **Precisão de valores monetários:** cálculos com `double` podem gerar diferenças de frações de centavo (ex.: 55,575). Os valores são arredondados para centavos e a comparação do valor pago usa uma tolerância de meio centavo.
- **Mesmo produto adicionado duas vezes:** era possível ultrapassar o estoque somando duas adições. O carrinho passou a juntar quantidades do mesmo produto e a descontar o que já está reservado.
- **Testes via PowerShell:** ao enviar entradas por pipe, o PowerShell 5.1 insere um marcador invisível (BOM UTF-8) no início, e a primeira opção era rejeitada. A leitura passou a ignorar esse marcador.

## 5. Testes

Sete casos de teste documentados em `docs/roteiro-testes.md`, incluindo os erros exigidos: estoque insuficiente (caso 4), código inexistente (casos 3 e 6) e valor pago menor que o total (caso 5). Todos rodam automaticamente com `make test` e no GitHub Actions a cada envio.
