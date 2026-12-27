
#include <stdio.h>
#include <stdlib.h>

#include "../src/min_heap.h"

int main(void)
{
    MinHeap heap;
    heap_init(&heap, 5);

    struct noeud *n1 = malloc(sizeof(struct noeud));
    struct noeud *n2 = malloc(sizeof(struct noeud));
    struct noeud *n3 = malloc(sizeof(struct noeud));
    struct noeud *n4 = malloc(sizeof(struct noeud));
    struct noeud *n5 = malloc(sizeof(struct noeud));

    if (!n1 || !n2 || !n3 || !n4 || !n5) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    n1->cout = 18;
    n2->cout = 7;
    n3->cout = 12;
    n4->cout = 3;
    n5->cout = 10;

    heap_insert(&heap, n1);
    heap_insert(&heap, n2);
    heap_insert(&heap, n3);
    heap_insert(&heap, n4);
    heap_insert(&heap, n5);

    printf("Extraction order:\n");

    while (!heap_is_empty(&heap)) {
        struct noeud *min_node = heap_extract_min(&heap);
        printf("%.0f ", min_node->cout);
    }

    printf("\n");

    free(n1);
    free(n2);
    free(n3);
    free(n4);
    free(n5);

    heap_free(&heap);

    return EXIT_SUCCESS;
}
