# Roteiro de testes — PDV Mercadinho

Cada caso tem um arquivo de entrada em [`tests/entradas/`](../tests/entradas/) e as linhas esperadas em [`tests/esperado/`](../tests/esperado/).

**Executar todos automaticamente:** `make test` (ou `sh tests/executar_testes.sh`).
**Executar um caso manualmente:** `build\pdv.exe < tests\entradas\caso04_estoque_insuficiente.txt` (Windows) ou `./build/pdv < tests/entradas/caso04_estoque_insuficiente.txt`.

Na demonstração ao vivo, basta digitar as entradas indicadas na coluna "Passos".

| # | Caso | Tipo | Passos | Resultado esperado |
|---|------|------|--------|--------------------|
| 1 | Cadastro e listagem | Sucesso | Cadastrar 101 Arroz 5kg (27,90 / 10), 102 Feijão (8,49 / **3**), 103 Óleo (7,99 / 25) → opção 3 | Três produtos listados; Feijão marcado com `<< BAIXO` e aviso de reposição. Preço com vírgula aceito. |
| 2 | Validações do cadastro | Erro | Menu: `abc`, `9`. Cadastrar 101; tentar outro com código **101**, nome vazio, nome com 38 caracteres, preço **-5**, preço `abc`, quantidade **-3**, quantidade `2.5` | Cada entrada inválida mostra `[ERRO]` e a pergunta é repetida até o valor ser válido. Código repetido é recusado. |
| 3 | Entrada em estoque e consulta | Erro + sucesso | Cadastrar 101 com 2 un. → opção 2: código **999** (inexistente), 101, quantidade 0, 10 → opção 4: código **555**, 101 | `Codigo 999 inexistente`; quantidade 0 recusada; estoque passa a 12; `Codigo 555 inexistente`; consulta mostra 12 unidades. |
| 4 | Estoque insuficiente | Erro | Cadastrar 101 com 3 un. → venda: adicionar 101 com **5** un., depois 3 un.; tentar adicionar 101 de novo → finalizar em dinheiro com R$ 100 | `Estoque insuficiente! Solicitado: 5 | Disponivel: 3`; segunda tentativa: sem unidades disponíveis (o carrinho reserva o estoque). Troco R$ 16,30, alerta de reposição e estoque 0. |
| 5 | Valor pago menor que o total | Erro | Cadastrar 201 Refrigerante (9,50) e 202 Pão (7,25) → venda: 2× 201 + 1× 202 → dinheiro: pagar **R$ 20**, depois R$ 30 | `Valor insuficiente! Total: R$ 26.25 | Faltam: R$ 6.25`; com R$ 30 o troco é R$ 3,75. |
| 6 | Desconto, PIX, remover item e relatório | Sucesso (extras) | Cadastrar 301 Café, 302 Açúcar, 303 Biscoito → venda: código **888**, 2× Café, 5× Açúcar, 1× Biscoito, remover Biscoito, desconto 10%, PIX → segunda venda 3× Açúcar no débito → opção 6 | Código 888 recusado; total R$ 61,75 → R$ 55,58 com desconto; relatório com 2 vendas, R$ 69,95 arrecadados, mais vendido: Açúcar (8 un.) e totais por forma de pagamento. |
| 7 | Venda cancelada e relatório vazio | Borda | Opção 6 sem vendas → opção 5 sem produtos → cadastrar 401 (5 un.) → venda: 2× 401 e cancelar (`s`) → opção 6 → consultar 401 | Relatório informa que não há vendas; venda bloqueada sem produtos; após cancelar, estoque continua 5 e relatório continua com 0 vendas. |
