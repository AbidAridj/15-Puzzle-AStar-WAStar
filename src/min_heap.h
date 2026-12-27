
#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include "node.h"

typedef struct {
    struct noeud **tab;
    int size;
    int capacity;
} MinHeap;

void heap_init(MinHeap *heap, int capacity);

void heap_insert(MinHeap *heap, struct noeud *node);

struct noeud *heap_extract_min(MinHeap *heap);

int heap_is_empty(MinHeap *heap);

void heap_free(MinHeap *heap);

#endif
