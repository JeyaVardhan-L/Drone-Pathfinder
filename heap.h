#ifndef HEAP_H
#define HEAP_H

typedef struct {
    int x, y;
    double f; // priority (f = g + h)
} HeapNode;

typedef struct {
    HeapNode *arr;
    int size;
    int capacity;
} MinHeap;

MinHeap* heap_create(int capacity);
void heap_free(MinHeap *h);
void heap_push(MinHeap *h, int x, int y, double f);
HeapNode heap_pop(MinHeap *h);
int heap_empty(MinHeap *h);

#endif

