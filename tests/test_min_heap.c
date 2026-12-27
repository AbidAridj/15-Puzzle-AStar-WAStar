#include <stdio.h>
#include <assert.h>

#include "../src/min_heap.h"

typedef char conf[4][4];

struct noeud {
    conf m;
    int g;
    int h;
    double cout;
    struct noeud *pere;
};

int main(void)
{
    MinHeap heap;

    struct noeud nodes[5] = {0};

    double values[] = {5, 2, 8, 1, 3};
    double expected[] = {1, 2, 3, 5, 8};

    assert(heap_init(&heap));

    for (int i = 0; i < 5; i++) {
        nodes[i].cout = values[i];

        assert(heap_insert(&heap, &nodes[i]));
    }

    printf("Extracting nodes in priority order:\n");

    for (int i = 0; i < 5; i++) {
        struct noeud *node = heap_extract_min(&heap);

        assert(node != NULL);
        assert(node->cout == expected[i]);

        printf("%.0f ", node->cout);
    }

    printf("\n");

    assert(heap_is_empty(&heap));

    heap_destroy(&heap);

    printf("Min-Heap test passed!\n");

    return 0;
}