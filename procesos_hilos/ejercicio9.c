#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

// Colores ANSI para la visualización
#define ANSI_RESET   "\x1b[0m"
#define ANSI_VERDE   "\x1b[32m"
#define ANSI_ROJO    "\x1b[31m"
#define ANSI_AMARILLO "\x1b[33m"
#define ANSI_CIAN    "\x1b[36m"
#define ANSI_NEGRITA "\x1b[1m"

// Identificador único (Handle/Key) con índice + generación para evitar punteros colgantes
typedef struct {
    uint32_t index;
    uint32_t generation;
} SlotKey;

// Cada ranura del SlotMap
typedef struct {
    void* data;          // Dato genérico
    uint32_t generation; // Versión del slot (se incrementa al borrar)
    uint32_t next_free;  // Índice del siguiente hueco libre (Free List)
    bool occupied;       // Estado del slot
} Slot;

// Estructura principal del SlotMap genérico
typedef struct {
    Slot* slots;
    size_t capacity;
    size_t size;
    size_t elem_size;
    uint32_t free_head;  // Inicio de la lista de huecos libres
} SlotMap;

// Crear / Inicializar el SlotMap
SlotMap* slotmap_create(size_t capacity, size_t elem_size) {
    SlotMap* sm = (SlotMap*)malloc(sizeof(SlotMap));
    sm->slots = (Slot*)calloc(capacity, sizeof(Slot));
    sm->capacity = capacity;
    sm->size = 0;
    sm->elem_size = elem_size;
    sm->free_head = 0;

    // Enlazar todos los slots inicialmente en la lista libre
    for (size_t i = 0; i < capacity; i++) {
        sm->slots[i].generation = 1;
        sm->slots[i].occupied = false;
        sm->slots[i].data = malloc(elem_size);
        sm->slots[i].next_free = (i + 1 < capacity) ? (uint32_t)(i + 1) : UINT32_MAX;
    }
    return sm;
}

// INSERT: Inserta en O(1) reutilizando huecos libres
SlotKey slotmap_insert(SlotMap* sm, const void* element) {
    SlotKey invalid = {UINT32_MAX, 0};
    if (!sm || sm->free_head == UINT32_MAX) {
        printf(ANSI_ROJO "[Error] SlotMap lleno, no se puede insertar.\n" ANSI_RESET);
        return invalid;
    }

    uint32_t idx = sm->free_head;
    Slot* slot = &sm->slots[idx];

    // Avanzar la cabeza de la lista libre al siguiente hueco
    sm->free_head = slot->next_free;

    memcpy(slot->data, element, sm->elem_size);
    slot->occupied = true;
    sm->size++;

    SlotKey key = {idx, slot->generation};
    return key;
}

// GET: Obtiene el puntero al dato en O(1) validando generación
void* slotmap_get(SlotMap* sm, SlotKey key) {
    if (!sm || key.index >= sm->capacity) return NULL;
    Slot* slot = &sm->slots[key.index];

    if (!slot->occupied || slot->generation != key.generation) {
        return NULL; // Clave expirada o slot vacío
    }
    return slot->data;
}

// ERASE: Elimina en O(1), incrementa generación y devuelve el slot a la lista libre
bool slotmap_erase(SlotMap* sm, SlotKey key) {
    if (!sm || key.index >= sm->capacity) return false;
    Slot* slot = &sm->slots[key.index];

    if (!slot->occupied || slot->generation != key.generation) {
        return false; // Evita doble borrado o acceso inválido
    }

    slot->occupied = false;
    slot->generation++; // Invalida llaves antiguas que apuntaban a este índice
    slot->next_free = sm->free_head;
    sm->free_head = key.index;
    sm->size--;
    return true;
}

// DESTROY: Libera toda la memoria del SlotMap
void slotmap_destroy(SlotMap* sm) {
    if (!sm) return;
    for (size_t i = 0; i < sm->capacity; i++) {
        free(sm->slots[i].data);
    }
    free(sm->slots);
    free(sm);
    printf(ANSI_CIAN "\n[Destroy] Memoria del SlotMap liberada correctamente.\n" ANSI_RESET);
}

// VISUALIZADOR DE MEMORIA CON COLORES ANSI
void slotmap_visualize(SlotMap* sm, void (*print_val)(const void*)) {
    printf("\n" ANSI_NEGRITA ANSI_CIAN "=== VISUALIZADOR DE MEMORIA SLOTMAP (Uso: %zu/%zu | FreeHead: %u) ===" ANSI_RESET "\n",
           sm->size, sm->capacity, sm->free_head);

    for (size_t i = 0; i < sm->capacity; i++) {
        Slot* s = &sm->slots[i];
        if (s->occupied) {
            printf(ANSI_VERDE "[Slot %zu | OCUPADO | Gen: %u] -> Valor: ", i, s->generation);
            if (print_val) print_val(s->data);
            printf(ANSI_RESET "\n");
        } else {
            printf(ANSI_ROJO "[Slot %zu | LIBRE   | Gen: %u] -> NextFree: %s" ANSI_RESET "\n",
                   i, s->generation,
                   (s->next_free == UINT32_MAX) ? "FIN" : "");
            if (s->next_free != UINT32_MAX) {
                printf(ANSI_AMARILLO "\033[1A\033[43C%u\n" ANSI_RESET, s->next_free);
            }
        }
    }
    printf("----------------------------------------------------------------------\n");
}

// Función auxiliar para imprimir enteros en el visualizador
void imprimir_int(const void* data) {
    printf("%d", *(const int*)data);
}

int main() {
    // Crear SlotMap genérico de capacidad 5 para enteros (sizeof(int))
    SlotMap* mapa = slotmap_create(5, sizeof(int));

    int v1 = 100, v2 = 200, v3 = 300, v4 = 400;
    SlotKey k1 = slotmap_insert(mapa, &v1);
    SlotKey k2 = slotmap_insert(mapa, &v2);
    SlotKey k3 = slotmap_insert(mapa, &v3);

    printf("1. Estado tras insertar 100, 200 y 300:");
    slotmap_visualize(mapa, imprimir_int);

    // Borrar el elemento del medio (200) para crear un hueco
    printf("2. Eliminando slot con valor 200 (k2)...");
    slotmap_erase(mapa, k2);
    slotmap_visualize(mapa, imprimir_int);

    // Probar que la llave antigua k2 ya no es válida (protección generacional)
    if (slotmap_get(mapa, k2) == NULL) {
        printf(ANSI_AMARILLO "[Seguridad] Acceso con llave antigua k2 bloqueado correctamente.\n" ANSI_RESET);
    }

    // Insertar 400: debe reutilizar exactamente el Slot 1 que quedó libre
    printf("3. Insertando 400 (reutiliza el hueco del Slot 1):");
    SlotKey k4 = slotmap_insert(mapa, &v4);
    slotmap_visualize(mapa, imprimir_int);

    int* recuperado = (int*)slotmap_get(mapa, k4);
    if (recuperado) {
        printf("Dato recuperado con k4: %d\n", *recuperado);
    }

    slotmap_destroy(mapa);
    return 0;
}
