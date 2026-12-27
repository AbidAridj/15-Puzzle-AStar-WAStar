
#include "min_heap.h"
#include <stdio.h>
#include <stdlib.h>

static void swap_nodes(struct noeud **a, struct noeud **b)
{
    struct noeud *temp = *a;
    *a = *b;
    *b = temp;
}

void heap_init(MinHeap *heap, int capacity)
{
    if (capacity <= 0) {
        capacity = 8;
    }

    heap->tab = malloc((size_t)capacity * sizeof(struct noeud *));

    if (heap->tab == NULL) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    heap->size = 0;
    heap->capacity = capacity;
}

void heap_insert(MinHeap *heap, struct noeud *node)
{
    if (heap == NULL || node == NULL) {
        return;
    }

    if (heap->size == heap->capacity) {
        int new_capacity = heap->capacity * 2;

        struct noeud **new_tab =
            realloc(heap->tab,
                    (size_t)new_capacity * sizeof(struct noeud *));

        if (new_tab == NULL) {
            fprintf(stderr, "Memory reallocation failed.\n");
            exit(EXIT_FAILURE);
        }

        heap->tab = new_tab;
        heap->capacity = new_capacity;
    }

    int index = heap->size;
    heap->tab[index] = node;
    heap->size++;

    /* Sift up */
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (heap->tab[parent]->cout <= heap->tab[index]->cout) {
            break;
        }

        swap_nodes(&heap->tab[parent], &heap->tab[index]);
        index = parent;
    }
}

struct noeud *heap_extract_min(MinHeap *heap)
{
    if (heap == NULL || heap->size == 0) {
        return NULL;
    }

    struct noeud *minimum = heap->tab[0];

    heap->size--;

    if (heap->size > 0) {
        heap->tab[0] = heap->tab[heap->size];

        /* Sift down */
        int index = 0;

        while (1) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            if (left < heap->size &&
                heap->tab[left]->cout < heap->tab[smallest]->cout) {
                smallest = left;
            }

            if (right < heap->size &&
                heap->tab[right]->cout < heap->tab[smallest]->cout) {
                smallest = right;
            }

            if (smallest == index) {
                break;
            }

            swap_nodes(&heap->tab[index], &heap->tab[smallest]);
            index = smallest;
        }
    }

    return minimum;
}

int heap_is_empty(MinHeap *heap)
{
    return heap == NULL || heap->size == 0;
}

void heap_free(MinHeap *heap)
{
    if (heap == NULL) {
        return;
    }

    free(heap->tab);

    heap->tab = NULL;
    heap->size = 0;
    heap->capacity = 0;
}
