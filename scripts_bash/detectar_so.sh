#!/bin/bash

# Verificar que se envió una IP o dominio como argumento (o pedirlo por teclado)
if [ -z "$1" ]; then
    read -p "Introduce la direccion IP o dominio del servidor: " OBJETIVO
else
    OBJETIVO=$1
fi

echo "Analizando $OBJETIVO..."

# Enviar 1 paquete ping con tiempo de espera máximo de 3 segundos
RESPUESTA=$(ping -c 1 -W 3 "$OBJETIVO" 2>/dev/null)

# Verificar si el servidor respondió
if [ $? -ne 0 ]; then
    echo "[Error] No se pudo alcanzar $OBJETIVO (host inalcanzable o bloquea ICMP/ping)."
    exit 1
fi

# Extraer el valor numérico del TTL usando grep y sed/awk
TTL=$(echo "$RESPUESTA" | grep -oE 'ttl=[0-9]+' | cut -d'=' -f2)

if [ -z "$TTL" ]; then
    echo "[Error] No se encontro el campo TTL en la respuesta."
    exit 1
fi

echo "TTL recibido: $TTL"

# Clasificar el Sistema Operativo según los valores estándar de TTL inicial
# (Cada salto/router por internet resta 1 al TTL original)
if [ "$TTL" -le 64 ]; then
    SO="Linux / Unix / macOS / Android (TTL inicial: 64)"
elif [ "$TTL" -le 128 ]; then
    SO="Windows (TTL inicial: 128)"
elif [ "$TTL" -le 255 ]; then
    SO="Cisco IOS / Solaris / Dispositivo de red (TTL inicial: 255)"
else
    SO="Sistema Operativo Desconocido"
fi

echo "Sistema Operativo estimado: $SO"
