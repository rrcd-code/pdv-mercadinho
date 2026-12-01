#!/bin/sh
# Executa os casos de teste automaticamente.
# Para cada arquivo em tests/entradas, o programa recebe as entradas pelo
# redirecionamento (<) e a saida e comparada com as linhas de tests/esperado:
# cada linha esperada precisa aparecer na saida do programa.
#
# Uso (a partir da raiz do projeto): sh tests/executar_testes.sh

if [ -f build/pdv.exe ]; then
    PROGRAMA=build/pdv.exe
elif [ -f build/pdv ]; then
    PROGRAMA=build/pdv
else
    echo "Executavel nao encontrado. Compile antes com 'make' ou 'build.bat'."
    exit 1
fi

mkdir -p tests/saidas
aprovados=0
reprovados=0

for entrada in tests/entradas/*.txt; do
    nome=$(basename "$entrada")
    esperado="tests/esperado/$nome"
    saida="tests/saidas/$nome"

    "$PROGRAMA" < "$entrada" > "$saida" 2>&1

    falhou=0
    while IFS= read -r linha || [ -n "$linha" ]; do
        [ -z "$linha" ] && continue
        if ! grep -qF -- "$linha" "$saida"; then
            [ $falhou -eq 0 ] && echo "[FALHOU] $nome"
            echo "         nao encontrado: $linha"
            falhou=1
        fi
    done < "$esperado"

    if [ $falhou -eq 0 ]; then
        echo "[PASSOU] $nome"
        aprovados=$((aprovados + 1))
    else
        reprovados=$((reprovados + 1))
    fi
done

echo
echo "Resultado: $aprovados passaram, $reprovados falharam."
echo "Saidas completas em tests/saidas/"
[ $reprovados -eq 0 ]
