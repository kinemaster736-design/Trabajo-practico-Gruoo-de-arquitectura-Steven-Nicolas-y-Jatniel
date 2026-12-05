#!/bin/bash

UMBRAL=85
ARCHIVO_LOG="alerta_ram.log"

ROJO="\e[31m"
VERDE="\e[32m"
AMARILLO="\e[33m"
RESET="\e[0m"

echo "Iniciando monitor de memoria RAM (Umbral de alerta: ${UMBRAL}%)..."
echo "Presiona Ctrl + C para detener."
echo "------------------------------------------------------------------"

while true; do
    # Calcular porcentaje de RAM usada usando 'free'
    PORCENTAJE=$(free | awk '/Mem:/ {printf("%.0f", $3/$2 * 100)}')
    HORA=$(date +"%Y-%m-%d %H:%M:%S")

    if [ "$PORCENTAJE" -gt "$UMBRAL" ]; then
        echo -e "${ROJO}[ALERTA - $HORA] Uso de RAM critico: ${PORCENTAJE}% (Supera el ${UMBRAL}%)${RESET}"

        # Obtener PID, nombre y %MEM del proceso que más RAM consume
        TOP_PROC=$(ps -eo pid,comm,%mem --sort=-%mem | sed -n '2p')
        PID_MAX=$(echo "$TOP_PROC" | awk '{print $1}')
        NOMBRE_MAX=$(echo "$TOP_PROC" | awk '{print $2}')
        MEM_MAX=$(echo "$TOP_PROC" | awk '{print $3}')

        # Guardar registro en alerta_ram.log
        echo "[$HORA] ALERTA RAM: ${PORCENTAJE}% | Proceso top: $NOMBRE_MAX (PID: $PID_MAX, Uso: ${MEM_MAX}%)" >> "$ARCHIVO_LOG"
        echo -e "${AMARILLO}Proceso con mayor consumo: $NOMBRE_MAX (PID: $PID_MAX - ${MEM_MAX}% RAM)${RESET}"
        echo "Registro guardado en $ARCHIVO_LOG."

        # Preguntar con límite máximo de 5 segundos (-t 5)
        read -t 5 -p "¿Deseas finalizar este proceso con kill -9? (s/n) [5s]: " RESPUESTA
        echo ""

        if [[ "$RESPUESTA" == "s" || "$RESPUESTA" == "S" ]]; then
            kill -9 "$PID_MAX" 2>/dev/null
            if [ $? -eq 0 ]; then
                echo -e "${VERDE}[OK] Proceso $NOMBRE_MAX (PID: $PID_MAX) terminado con kill -9.${RESET}"
                echo "[$HORA] ACCION: Proceso $NOMBRE_MAX (PID: $PID_MAX) eliminado por el usuario." >> "$ARCHIVO_LOG"
            else
                echo -e "${ROJO}[Error] No se pudo matar el proceso (requiere sudo o ya cerro).${RESET}"
            fi
        else
            echo "Sin accion (tiempo agotado o respuesta negativa). Continuando monitoreo..."
        fi
        echo "------------------------------------------------------------------"
    else
        echo -e "${VERDE}[$HORA] Uso de RAM normal: ${PORCENTAJE}%${RESET}"
    fi

    sleep 3
done
