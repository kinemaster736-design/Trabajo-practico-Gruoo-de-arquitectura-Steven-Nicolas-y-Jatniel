# Trabajo Práctico Grupal — Arquitectura Computacional y Sistemas Operativos

**Universidad Católica Boliviana "San Pablo"**
Facultad de Ingeniería · Ingeniería de Sistemas · **SIS-133**

## Integrantes

| Nombre | Rol / Ejercicios |
|--------|------------------|
| Steven | _(completar apellido y ejercicios)_ |
| Nicolás | _(completar apellido y ejercicios)_ |
| Jatniel | _(completar apellido y ejercicios)_ |

- **Docente:** _(completar)_
- **Fecha de defensa:** día del 3.er parcial
- **Sistema usado:** Linux (Ubuntu)

---

## Descripción

Este repositorio contiene los códigos del trabajo práctico grupal de la materia. El trabajo se divide en dos partes: **Procesos e Hilos** (programas en C) y **Bash Linux** (administración del sistema, scripts y virtualización).

El informe en PDF (con carátula, enunciados y capturas de ejecución) enlaza a este repositorio.

---

## Estructura del repositorio

```
.
├── procesos_hilos/    # Ejercicios 1 a 9 (lenguaje C)
├── ejercicio12/       # Estructura de archivos, propietarios, grupos y permisos
├── scripts_bash/      # Ejercicios 13 a 15 (scripts .sh)
└── README.md
```

---

## Parte 1: Procesos e Hilos (`procesos_hilos/`)

| N.º | Ejercicio | Conceptos |
|-----|-----------|-----------|
| 1 | Un proceso padre crea tres hijos. Cada hijo imprime su PID y el de su padre, duerme entre 1 y 3 s y termina con un código de salida distinto. El padre espera, e imprime el orden de finalización y los códigos. | `fork`, `wait`, `waitpid`, `exit` |
| 2 | El padre envía un arreglo de 10 enteros al hijo por una tubería. El hijo calcula el promedio y lo devuelve por una segunda tubería. | `pipe` (dos tuberías), `read`, `write` |
| 3 | Conteo de números primos en 10 millones de enteros aleatorios con 4 hilos. Mutex en la sección crítica sobre variables globales. | `pthread`, `mutex` |
| 4 | Estacionamiento con 3 plazas y 8 autos (hilos). Mensajes "Auto X estacionado" y "Auto X saliendo". Espera de 2 s dentro de la plaza. | semáforos (`sem_t`) |
| 5 | Cuatro procesos con `fork()`: el primero imprime "proceso 1"; los otros ejecutan `ls -l`, `touch texto.txt` y `cat` del archivo `.c` del programa. | `fork`, `execlp` / `execvp` |
| 6 | Aproximación de π con la serie de Leibniz usando 4 hilos. | hilos, división de trabajo |
| 7 | Dos procesos hijos. El primero crea dos hilos (fecha por consola cada 2 s y fecha en un `.txt` cada 3 s). El segundo crea dos hilos que buscan un número `x` (ingresado por teclado) en un arreglo de 10 millones de enteros. La ejecución dura más de 20 s. | `fork` + hilos, archivos, búsqueda paralela |
| 8 | Buffer circular de tamaño 5, con dos productores y dos consumidores. Dos semáforos (iniciados en 5 y en 0) y un mutex para proteger el buffer. | productor-consumidor, semáforos, mutex |
| 9 | Optimizador de memoria **slotmap** genérico con `insert`, `erase`, `get` y `destroy`, más un visualizador de memoria con colores ANSI. | estructuras de datos, genericidad con `void*`, claves con generación |

### Compilación y ejecución

Todos los programas están escritos en C:

```bash
gcc ejercicio1.c -o ejercicio1
./ejercicio1
```

Los ejercicios con hilos necesitan la bandera `-pthread`, y el ejercicio 3 además `-lm` (usa `sqrt` de la biblioteca matemática):

```bash
gcc ejercicio3.c -o ejercicio3 -pthread -lm   # ejercicio 3
gcc ejercicio4.c -o ejercicio4 -pthread       # ejercicios 4, 6, 7 y 8
```

> Reemplazar los nombres por los de tus archivos dentro de `procesos_hilos/`. El ejercicio 5 ejecuta `cat ejercicio5.c`, así que el archivo debe llamarse exactamente así y ejecutarse desde su misma carpeta.

---

## Parte 2: Bash Linux

### Ejercicio 10: zsh, Powerlevel10k y Neovim

Instalación y configuración de **zsh**, **Powerlevel10k** y **Neovim** con los plugins `bat`, `lsd`, `sudo`, resaltador de sintaxis y autocompletado de comandos.
Se documenta con capturas en el informe PDF (no tiene código en este repositorio).

### Ejercicio 11: Usuarios y grupos

Creación de los usuarios y grupos indicados en el enunciado (`dev`, `design` e `IA`, con sus integrantes). Se documenta con capturas en el informe PDF.

### Ejercicio 12: Estructura de archivos, propietarios y permisos (`ejercicio12/`)

Generación desde la shell de la estructura de directorios y archivos del enunciado (`obj`, `source`, `css`, `html`, `code`, `resource` y `config.rc`), asignando a cada elemento su **propietario**, **grupo** y **atributos** (permisos) mediante `mkdir`, `touch`, `chmod`, `chown` y `chgrp`.

### Ejercicios 13 a 15: Scripts (`scripts_bash/`)

| N.º | Script | Qué hace |
|-----|--------|----------|
| 13 | Detector de sistema operativo | Recibe una dirección IP, ejecuta `ping` y filtra el valor **TTL** para deducir el sistema operativo del servidor (por ejemplo, TTL ≈ 64 → Linux, ≈ 128 → Windows). |
| 14 | Monitor de criptomonedas | Recibe `bitcoin` o `ethereum` y un monto. Cada 10 s consulta una API gratuita (CoinGecko o Mempool), extrae el precio en dólares y calcula el valor del monto. Imprime en **verde** si el precio sube y en **rojo** si baja respecto a la lectura anterior. |
| 15 | Monitor de memoria RAM | Vigila el uso de RAM. Si supera el **85 %**, identifica el proceso que más memoria consume (excluyendo procesos críticos), registra fecha, hora, nombre y PID en `alerta_ram.log`, y pregunta al usuario si desea finalizarlo con `kill -9` (tiempo límite de 5 s con `read -t 5`). |

Ejecución:

```bash
chmod +x nombre_script.sh
./nombre_script.sh [argumentos]
```

Ejemplo para el ejercicio 14:

```bash
./nombre_script.sh bitcoin 0.5
```

> Los scripts 13 y 14 requieren conexión a internet. El 14 usa `curl`; si se parsea JSON con `jq`, instalarlo con `sudo apt install jq`.

### Ejercicios 16 a 18: Virtualización

| N.º | Sistema virtualizado | Herramienta |
|-----|----------------------|-------------|
| 16 | Windows | _(VirtualBox / QEMU / VMware)_ |
| 17 | Sistema operativo móvil (Android o iOS) | _(VirtualBox / QEMU / VMware)_ |
| 18 (opcional) | macOS | _(VirtualBox / QEMU / VMware)_ |

Se documentan con capturas en el informe PDF.

---

## Requisitos

- Distribución Linux (probado en Ubuntu)
- `gcc` y la biblioteca `pthread`
- `curl` (y opcionalmente `jq`) para el ejercicio 14
- Bash 4 o superior

Instalación de las herramientas de compilación en Ubuntu:

```bash
sudo apt update
sudo apt install build-essential curl jq
```

---

## Clonar el repositorio

```bash
git clone https://github.com/kinemaster736-design/Trabajo-practico-Gruoo-de-arquitectura-Steven-Nicolas-y-Jatniel.git
cd Trabajo-practico-Gruoo-de-arquitectura-Steven-Nicolas-y-Jatniel
```
