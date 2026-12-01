# PDV Mercadinho em C

![CI](https://github.com/rrcd-code/pdv-mercadinho/actions/workflows/ci.yml/badge.svg)

Sistema de **Ponto de Venda (PDV)** de terminal para um mercadinho de bairro, escrito em **C (C99)**.
Controla o cadastro de produtos, a entrada em estoque e vendas com vários itens, com cálculo de troco e relatório do dia.

> Trabalho prático da disciplina **Programação Imperativa e Funcional (PIF)** — CESAR School, 2026.2.
> Todos os dados ficam **apenas em memória** (não há persistência em arquivo, conforme o enunciado).

---

## Funcionalidades

| # | Opção do menu | O que faz |
|---|---------------|-----------|
| 1 | Cadastrar produto | Código, nome, preço e quantidade inicial. Bloqueia código repetido, preço ≤ 0 e quantidade negativa. |
| 2 | Dar entrada em estoque | Soma a quantidade recebida ao estoque de um produto já cadastrado. |
| 3 | Listar estoque | Tabela com todos os produtos, destacando os com **estoque baixo** (< 5 unidades). |
| 4 | Consultar produto | Busca por código e mostra os dados do produto. |
| 5 | Realizar venda | Carrinho com vários itens, validação de estoque, subtotal por item, total, pagamento e troco. Dá baixa no estoque ao finalizar. |
| 6 | Relatório do dia | Nº de vendas, total arrecadado, produto mais vendido, ticket médio e totais por forma de pagamento. |
| 7 | Sair | Encerra o programa. |

### Extras (bônus)

- **Ponteiros** na passagem de parâmetros (`Produto *`, `Carrinho *`, retorno de troco/valor pago por referência).
- **Formas de pagamento:** dinheiro (com troco), cartão de débito, cartão de crédito e PIX.
- **Desconto** percentual na venda (até 50%).
- **Alerta de reposição** após cada venda e na listagem do estoque.
- **Remover item** do carrinho e **cancelar venda** sem alterar o estoque.
- Entrada numérica robusta: textos como `abc` ou `12x` são rejeitados; preços aceitam `4,50` ou `4.50`.
- **Testes automatizados** com entradas redirecionadas e **CI** no GitHub Actions.

---

## Como compilar e executar

Pré-requisito: **GCC** (no Windows, MinGW ou MSYS2). Verifique com `gcc --version`.

```bash
git clone https://github.com/rrcd-code/pdv-mercadinho.git
cd pdv-mercadinho
```

**Windows (MinGW)**

```bat
build.bat
build\pdv.exe
```

ou, com make: `mingw32-make` e depois `build\pdv.exe`.

**Linux / macOS / MSYS2**

```bash
make        # compila em build/pdv
make run    # compila e executa
```

**Comando manual (qualquer sistema)**

```bash
gcc -std=c99 -Wall -Wextra -pedantic -Iinclude src/*.c -o build/pdv
```

### Rodando os testes

```bash
make test                     # ou: sh tests/executar_testes.sh
```

Cada arquivo de `tests/entradas/` é enviado ao programa via redirecionamento (`build/pdv < arquivo`) e a saída é conferida com `tests/esperado/`. O roteiro completo está em [docs/roteiro-testes.md](docs/roteiro-testes.md).

---

## Como usar

1. Cadastre alguns produtos (opção **1**).
2. Liste o estoque (opção **3**) para conferir.
3. Abra uma venda (opção **5**) e use o menu do carrinho:
   ```
   1) Adicionar item   2) Remover item   3) Ver carrinho
   4) Finalizar compra 0) Cancelar venda
   ```
4. Ao finalizar: informe se há desconto, escolha a forma de pagamento e, se for dinheiro, o valor pago.
5. Consulte o relatório do dia (opção **6**).

Em qualquer pergunta de código ou quantidade, digitar **0** cancela/volta.

---

## Estrutura do projeto

```
pdv-mercadinho/
├── include/              # Cabeçalhos (.h): structs, constantes e protótipos
│   ├── config.h          # Limites e regras (MAX_PRODUTOS, ESTOQUE_MINIMO...)
│   ├── produto.h         # struct Produto
│   ├── estoque.h
│   ├── venda.h           # structs ItemCarrinho e Carrinho
│   ├── pagamento.h       # enum FormaPagamento
│   ├── relatorio.h       # struct ResumoDia
│   ├── interface.h       # enum OpcaoMenu
│   └── utils.h
├── src/                  # Implementação (.c)
│   ├── main.c            # Laço do menu principal
│   ├── estoque.c         # Opções 1 a 4 + busca de produto
│   ├── venda.c           # Opção 5: carrinho, desconto, baixa no estoque
│   ├── pagamento.c       # Formas de pagamento e troco
│   ├── relatorio.c       # Opção 6
│   ├── interface.c       # Menus, títulos e mensagens
│   └── utils.c           # Leitura e validação de entradas
├── tests/
│   ├── entradas/         # Entradas de cada caso de teste
│   ├── esperado/         # Linhas que devem aparecer na saída
│   └── executar_testes.sh
├── docs/
│   ├── roteiro-testes.md # Roteiro de demonstração (7 casos)
│   └── relatorio.md      # Modelo do relatório (exportar para PDF)
├── .github/workflows/ci.yml
├── Makefile
└── build.bat
```

| Módulo | Responsabilidade |
|--------|------------------|
| `main` | Exibe o menu em repetição e chama a função de cada opção. |
| `estoque` | Guarda o vetor `Produto produtos[MAX_PRODUTOS]` (privado, `static`) e implementa cadastro, entrada, listagem e consulta. |
| `venda` | Gerencia o `Carrinho` (vetor de `ItemCarrinho`), finaliza a compra e dá baixa no estoque. |
| `pagamento` | Escolhe a forma de pagamento, valida o valor pago e calcula o troco. |
| `relatorio` | Acumula os dados das vendas em uma `struct ResumoDia` e exibe o relatório. |
| `interface` | Menus, títulos e mensagens padronizadas (`[ERRO]`, `[OK]`, `[AVISO]`). |
| `utils` | Leitura com `fgets` + conversão (`strtol`/`strtod`) e laços de validação. |

---

## Decisões de projeto

- **Vetor de structs** em vez de vetores paralelos: cada `Produto` agrupa código, nome, preço e quantidade, o que deixa o código mais legível.
- **Encapsulamento:** o vetor de produtos é `static` dentro de `estoque.c`; os outros módulos acessam por funções (`buscarProdutoPorCodigo`, `obterProdutoPorIndice`).
- **Carrinho com ponteiros:** cada `ItemCarrinho` guarda um `Produto *` apontando para o produto do estoque, então a baixa altera o produto original diretamente.
- **Estoque só muda após o pagamento:** se a venda for cancelada ou o pagamento não for concluído, nada é alterado. Itens já no carrinho “reservam” estoque, impedindo vender mais do que existe.
- **Leitura com `fgets`** em vez de `scanf`: evita laço infinito quando o usuário digita letras e permite validar a linha inteira.
- **Valores monetários em `double`**, arredondados para centavos; a comparação do valor pago usa tolerância de meio centavo.
- Textos sem acentos na saída do programa para exibir corretamente em qualquer terminal (Windows/Linux).

## Limites

Definidos em [include/config.h](include/config.h):

| Constante | Valor |
|-----------|-------|
| `MAX_PRODUTOS` | 50 produtos |
| `MAX_ITENS_VENDA` | 20 itens distintos por venda |
| `TAM_NOME` | 30 caracteres (+ `'\0'`) |
| `ESTOQUE_MINIMO` | 5 unidades (abaixo disso = estoque baixo) |
| `DESCONTO_MAXIMO` | 50% |

---

## Integrantes

| Nome | Papel |
|------|-------|
| _a preencher_ | _a preencher_ |
