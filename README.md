<h1 align="center">🛒 PDV Mercadinho em C</h1>

<p align="center">
  Sistema de <b>Ponto de Venda</b> de terminal para um mercadinho de bairro, escrito em <b>C99</b>.<br>
  Cadastro de produtos · Controle de estoque · Vendas com carrinho · Troco · Relatório do dia
</p>

<p align="center">
  <img alt="CI" src="https://github.com/rrcd-code/pdv-mercadinho/actions/workflows/ci.yml/badge.svg">
  <img alt="Linguagem C" src="https://img.shields.io/badge/linguagem-C99-blue">
  <img alt="Plataformas" src="https://img.shields.io/badge/plataformas-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey">
  <img alt="Disciplina" src="https://img.shields.io/badge/CESAR%20School-PIF%202026.2-orange">
</p>

---

## 📑 Sumário

- [Início rápido](#-início-rápido)
- [Passo a passo para rodar](#-passo-a-passo-para-rodar)
  - [1. Instalar o GCC](#1-instalar-o-gcc)
  - [2. Baixar o projeto](#2-baixar-o-projeto)
  - [3. Compilar](#3-compilar)
  - [4. Executar](#4-executar)
- [Exemplo de uso](#-exemplo-de-uso)
- [Rodando os testes](#-rodando-os-testes)
- [Problemas comuns](#-problemas-comuns)
- [Funcionalidades](#-funcionalidades)
- [Estrutura do projeto](#-estrutura-do-projeto)
- [Decisões de projeto](#-decisões-de-projeto)
- [Integrantes](#-integrantes)

---

## ⚡ Início rápido

Já tem `gcc` e `git` instalados? São só três comandos:

<table>
<tr><th>🪟 Windows (PowerShell ou CMD)</th><th>🐧 Linux / 🍎 macOS</th></tr>
<tr>
<td>

```bat
git clone https://github.com/rrcd-code/pdv-mercadinho.git
cd pdv-mercadinho
.\build.bat
.\build\pdv.exe
```

</td>
<td>

```bash
git clone https://github.com/rrcd-code/pdv-mercadinho.git
cd pdv-mercadinho
make run
```

</td>
</tr>
</table>

---

## 🧭 Passo a passo para rodar

### 1. Instalar o GCC

Confira se já está instalado:

```bash
gcc --version
```

Se aparecer a versão, pule para o [passo 2](#2-baixar-o-projeto). Se não:

<details>
<summary><b>🪟 Windows</b></summary>

Escolha **uma** das opções:

- **MSYS2 (recomendado):**
  1. Baixe e instale em <https://www.msys2.org>.
  2. Abra o terminal **MSYS2 UCRT64** e rode:
     ```bash
     pacman -S mingw-w64-ucrt-x86_64-gcc make
     ```
  3. Adicione `C:\msys64\ucrt64\bin` à variável de ambiente **Path** do Windows.
- **MinGW clássico:** instale pelo *MinGW Installation Manager* o pacote `mingw32-gcc-g++` e adicione `C:\MinGW\bin` ao **Path**.

Feche e abra o terminal de novo e teste `gcc --version`.
</details>

<details>
<summary><b>🐧 Linux (Ubuntu/Debian)</b></summary>

```bash
sudo apt update
sudo apt install build-essential git
```
</details>

<details>
<summary><b>🍎 macOS</b></summary>

```bash
xcode-select --install
```
Isso instala `gcc` (clang), `make` e `git`.
</details>

### 2. Baixar o projeto

```bash
git clone https://github.com/rrcd-code/pdv-mercadinho.git
cd pdv-mercadinho
```

> Sem Git? No GitHub, clique em **Code → Download ZIP**, extraia e abra o terminal dentro da pasta.

### 3. Compilar

Use **uma** das formas abaixo. Todas geram o executável dentro da pasta `build/`.

| Sistema | Comando | Gera |
|---------|---------|------|
| Windows (script pronto) | `.\build.bat` | `build\pdv.exe` |
| Windows com make | `mingw32-make` | `build\pdv.exe` |
| Linux / macOS / MSYS2 | `make` | `build/pdv` |
| Manual (qualquer um) | `gcc -std=c99 -Wall -Wextra -Iinclude src/*.c -o build/pdv` | `build/pdv` |

> No comando manual, crie a pasta antes: `mkdir build`.

Se tudo der certo, você verá:

```
Compilado com sucesso: build\pdv.exe
```

### 4. Executar

```bash
.\build\pdv.exe     # Windows
./build/pdv         # Linux / macOS
```

O menu principal aparece e fica em repetição até você escolher **7) Sair**:

```
================================================================
                         MENU PRINCIPAL
================================================================
  1) Cadastrar produto
  2) Dar entrada em estoque
  3) Listar estoque
  4) Consultar produto
  5) Realizar venda
  6) Relatorio do dia
  7) Sair
----------------------------------------------------------------
Escolha uma opcao:
```

> ⚠️ Os dados ficam **apenas em memória**: ao sair, tudo é apagado (exigência do enunciado).

---

## 🎬 Exemplo de uso

Roteiro rápido para ver o sistema funcionando:

**1. Cadastre um produto** (opção `1`):

```
Codigo (0 para cancelar): 201
Nome (ate 30 caracteres): Refrigerante 2L
Preco de venda (R$): 9,50
Quantidade inicial: 10
[OK] Produto cadastrado com sucesso!
```

**2. Faça uma venda** (opção `5`) — adicione itens e finalize:

```
--- Carrinho: 0 item(ns) | Total: R$ 0.00 ---
  1) Adicionar item
  2) Remover item
  3) Ver carrinho
  4) Finalizar compra
  0) Cancelar venda
Opcao: 1
Codigo do produto (0 para voltar): 201
Produto: Refrigerante 2L | R$ 9.50 | Disponivel: 10
Quantidade (0 para voltar): 2
[OK] 2 x Refrigerante 2L adicionado(s). Subtotal do item: R$ 19.00 | Total da compra: R$ 19.00
```

**3. Pague** — se o valor for menor que o total, o sistema avisa e pede de novo:

```
Aplicar desconto? (s/n): n
TOTAL A PAGAR: R$ 19.00
Forma de pagamento: 1
Valor pago em dinheiro (0 para voltar): R$ 15
[ERRO] Valor insuficiente! Total: R$ 19.00 | Faltam: R$ 4.00
Valor pago em dinheiro (0 para voltar): R$ 20
...
Troco ..............: R$       1.00
```

**4. Veja o resultado** no **Relatório do dia** (opção `6`).

> 💡 Dicas: digitar **0** em qualquer pergunta de código ou quantidade cancela/volta. Preços aceitam vírgula ou ponto (`9,50` ou `9.50`).

---

## 🧪 Rodando os testes

O projeto tem **7 casos de teste automatizados**. Cada um envia uma sequência de entradas ao programa e confere se as mensagens esperadas aparecem.

```bash
make test                      # Linux / macOS / MSYS2
sh tests/executar_testes.sh    # Windows com Git Bash
```

Saída esperada:

```
[PASSOU] caso01_cadastro_listagem.txt
[PASSOU] caso02_validacoes_cadastro.txt
[PASSOU] caso03_entrada_consulta.txt
[PASSOU] caso04_estoque_insuficiente.txt
[PASSOU] caso05_valor_insuficiente.txt
[PASSOU] caso06_desconto_pix_relatorio.txt
[PASSOU] caso07_venda_cancelada.txt

Resultado: 7 passaram, 0 falharam.
```

Para rodar **um caso só** e ver a saída completa:

```bash
.\build\pdv.exe < tests\entradas\caso04_estoque_insuficiente.txt   # Windows (CMD)
./build/pdv < tests/entradas/caso04_estoque_insuficiente.txt       # Linux / macOS
```

> No PowerShell o `<` não funciona; use `Get-Content tests\entradas\caso04_estoque_insuficiente.txt | .\build\pdv.exe`.

O que cada caso cobre está em [docs/roteiro-testes.md](docs/roteiro-testes.md), incluindo os erros exigidos: **estoque insuficiente**, **código inexistente** e **valor pago menor que o total**.

---

## 🩺 Problemas comuns

| Problema | Solução |
|----------|---------|
| `'gcc' não é reconhecido como um comando...` | O GCC não está no **Path**. Veja o [passo 1](#1-instalar-o-gcc) e reabra o terminal. |
| `'build.bat' não é reconhecido...` (PowerShell) | No PowerShell é preciso o `.\` na frente: `.\build.bat`. |
| `make: command not found` no Windows | Use `mingw32-make` ou simplesmente `.\build.bat`. |
| `fatal error: config.h: No such file or directory` | Faltou o `-Iinclude` no comando de compilação, ou o terminal não está na raiz do projeto. |
| Acentos estranhos no terminal | O programa não usa acentos na saída justamente para evitar isso; se digitar nomes com acento, eles podem aparecer diferentes no Windows. |
| O programa "fecha sozinho" ao receber um arquivo | É o esperado: quando as entradas do arquivo acabam, ele encerra com a mensagem *Fim da entrada de dados*. |

---

## ✨ Funcionalidades

| # | Opção | O que faz |
|---|-------|-----------|
| 1 | Cadastrar produto | Código, nome, preço e quantidade inicial. Bloqueia código repetido, preço ≤ 0 e quantidade negativa. |
| 2 | Dar entrada em estoque | Soma a quantidade recebida ao estoque de um produto já cadastrado. |
| 3 | Listar estoque | Tabela com todos os produtos, destacando os com **estoque baixo** (< 5 unidades). |
| 4 | Consultar produto | Busca por código e mostra os dados do produto. |
| 5 | Realizar venda | Carrinho com vários itens, validação de estoque, subtotal por item, total, pagamento e troco. Dá baixa no estoque ao finalizar. |
| 6 | Relatório do dia | Nº de vendas, total arrecadado, produto mais vendido, ticket médio e totais por forma de pagamento. |
| 7 | Sair | Encerra o programa. |

**Extras (bônus):**

- 🔗 **Ponteiros** na passagem de parâmetros (`Produto *`, `Carrinho *`, troco e valor pago por referência).
- 💳 **Formas de pagamento:** dinheiro (com troco), débito, crédito e PIX.
- 🏷️ **Desconto** percentual na venda (até 50%).
- 📦 **Alerta de reposição** após cada venda e na listagem.
- ➖ **Remover item** do carrinho e **cancelar venda** sem alterar o estoque.
- 🛡️ Entrada robusta: `abc` ou `12x` são rejeitados sem travar o programa.
- ✅ **Testes automatizados** e **CI** no GitHub Actions.

---

## 🗂️ Estrutura do projeto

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
│   ├── relatorio.pdf     # Relatório entregável (2 páginas)
│   └── relatorio.md      # Mesmo conteúdo em Markdown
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

## 🧠 Decisões de projeto

- **Vetor de structs** em vez de vetores paralelos: cada `Produto` agrupa código, nome, preço e quantidade.
- **Encapsulamento:** o vetor de produtos é `static` dentro de `estoque.c`; os outros módulos usam funções como `buscarProdutoPorCodigo`.
- **Carrinho com ponteiros:** cada `ItemCarrinho` guarda um `Produto *` para o produto do estoque, então a baixa altera o original.
- **Estoque só muda após o pagamento:** cancelou ou desistiu do pagamento, nada é alterado. Itens no carrinho “reservam” estoque.
- **`fgets` em vez de `scanf`:** evita laço infinito quando o usuário digita letras e permite validar a linha inteira.
- **Dinheiro em `double`**, arredondado para centavos, com tolerância de meio centavo na comparação do valor pago.

### Limites ([include/config.h](include/config.h))

| Constante | Valor |
|-----------|-------|
| `MAX_PRODUTOS` | 50 produtos |
| `MAX_ITENS_VENDA` | 20 itens distintos por venda |
| `TAM_NOME` | 30 caracteres |
| `ESTOQUE_MINIMO` | 5 unidades |
| `DESCONTO_MAXIMO` | 50% |

---

## 📄 Entregáveis

| Entregável | Onde está |
|------------|-----------|
| Código-fonte em C | [src/](src/) e [include/](include/) |
| Relatório em PDF (2 páginas) | [docs/relatorio.pdf](docs/relatorio.pdf) |
| Roteiro de testes (7 casos) | [docs/roteiro-testes.md](docs/roteiro-testes.md) + [tests/](tests/) |

---

## 👥 Integrantes

| Nome | Papel |
|------|-------|
| Rhaldney Robert Chaves Diniz | Desenvolvedor |

<p align="center"><sub>Trabalho prático de <b>Programação Imperativa e Funcional</b> — CESAR School, 2026.2</sub></p>
