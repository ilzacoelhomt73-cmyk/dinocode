#!/bin/bash

quantidade=${1:-100}

obstaculos=(
    "|" "-" "||" "#" "X" "^" "^^" "[]" "###"
    "!" "?" "T" "==" "@"
)

caracteres='abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%&*+-_=()[]{}'

for ((i = 0; i < quantidade; i++)); do
    tipo=$((RANDOM % 3))

    case $tipo in
        0)
            echo
            ;;
        1)
            indice=$((RANDOM % ${#obstaculos[@]}))
            echo "${obstaculos[$indice]}"
            ;;
        2)
            tamanho=$((RANDOM % 12 + 3))
            texto=""

            for ((j = 0; j < tamanho; j++)); do
                pos=$((RANDOM % ${#caracteres}))
                texto+="${caracteres:$pos:1}"
            done

            echo "$texto"
            ;;
    esac
done

