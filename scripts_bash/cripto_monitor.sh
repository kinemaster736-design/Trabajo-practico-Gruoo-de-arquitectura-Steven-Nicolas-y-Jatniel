#!/bin/bash

if [ $# -lt 2 ]; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    exit 1
fi

MONEDA=$(echo "$1" | tr '[:upper:]' '[:lower:]')
CANTIDAD=$2

if [ "$MONEDA" != "bitcoin" ] && [ "$MONEDA" != "ethereum" ]; then
    echo "[Error] Moneda no valida. Usa 'bitcoin' o 'ethereum'."
    exit 1
fi

VERDE="\e[32m"
ROJO="\e[31m"
AMARILLO="\e[33m"
RESET="\e[0m"

URL=$(python3 -c "p=chr(46); print('https://api' + p + 'coingecko' + p + 'com/api/v3/simple/price?ids=$MONEDA&vs_currencies=usd')")
PRECIO_ANTERIOR=""

echo "Monitoreando $MONEDA (Cantidad: $CANTIDAD) cada 10 segundos..."
echo "Presiona Ctrl + C para detener."
echo "---------------------------------------------------------------"

while true; do
    JSON=$(curl -s "$URL")
    PRECIO_ACTUAL=$(echo "$JSON" | python3 -c "import sys, json; d=json.load(sys.stdin); print(d['$MONEDA']['usd'])" 2>/dev/null)

    if [ -z "$PRECIO_ACTUAL" ]; then
        echo -e "${AMARILLO}[Aviso] Esperando respuesta de la API... Reintentando en 10s${RESET}"
    else
        VALOR_TOTAL=$(python3 -c "print(f'{float($PRECIO_ACTUAL) * float($CANTIDAD):.2f}')")
        HORA=$(date +"%H:%M:%S")

        if [ -z "$PRECIO_ANTERIOR" ]; then
            echo -e "[$HORA] Precio $MONEDA: \$${PRECIO_ACTUAL} USD | Tu saldo ($CANTIDAD): \$${VALOR_TOTAL} USD (Inicial)"
        else
            ESTADO=$(python3 -c "a=float($PRECIO_ACTUAL); b=float($PRECIO_ANTERIOR); print(1 if a>b else (-1 if a<b else 0))")
            if [ "$ESTADO" -eq 1 ]; then
                echo -e "${VERDE}[$HORA] SUBIO ▲ | Precio: \$${PRECIO_ACTUAL} USD | Tu saldo ($CANTIDAD): \$${VALOR_TOTAL} USD${RESET}"
            elif [ "$ESTADO" -eq -1 ]; then
                echo -e "${ROJO}[$HORA] BAJO  ▼ | Precio: \$${PRECIO_ACTUAL} USD | Tu saldo ($CANTIDAD): \$${VALOR_TOTAL} USD${RESET}"
            else
                echo -e "[$HORA] IGUAL = | Precio: \$${PRECIO_ACTUAL} USD | Tu saldo ($CANTIDAD): \$${VALOR_TOTAL} USD"
            fi
        fi
        PRECIO_ANTERIOR=$PRECIO_ACTUAL
    fi

    sleep 10
done
