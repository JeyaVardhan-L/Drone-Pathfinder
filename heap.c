#include <stdio.h>
#include <stdlib.h>
#include "heap.h"

MinHeap* heap_create(int capacity) {
    MinHeap *h = malloc(sizeof(MinHeap));
    h->arr = malloc(sizeof(HeapNode) * capacity);
    h->size = 0;
    h->capacity = capacity;
    return h;
}

void heap_free(MinHeap *h) {
    if (!h) return;
    free(h->arr);
    free(h);
}

static void swap(HeapNode *a, HeapNode *b) {
    HeapNode t = *a; *a = *b; *b = t;
}

void heap_push(MinHeap *h, int x, int y, double f) {
    if (h->size == h->capacity) {
        // simple resize
        h->capacity *= 2;
        h->arr = realloc(h->arr, sizeof(HeapNode) * h->capacity);
    }
    int i = h->size++;
    h->arr[i].x = x;
    h->arr[i].y = y;
    h->arr[i].f = f;
    // heapify up
    while (i > 0) {
        int p = (i - 1) / 2;
        if (h->arr[p].f <= h->arr[i].f) break;
        swap(&h->arr[p], &h->arr[i]);
        i = p;
    }
}

HeapNode heap_pop(MinHeap *h) {
    HeapNode res = h->arr[0];
    h->arr[0] = h->arr[--h->size];
    int i = 0;
    while (1) {
        int l = 2*i + 1, r = 2*i + 2, smallest = i;
        if (l < h->size && h->arr[l].f < h->arr[smallest].f) smallest = l;
        if (r < h->size && h->arr[r].f < h->arr[smallest].f) smallest = r;
        if (smallest == i) break;
        swap(&h->arr[i], &h->arr[smallest]);
        i = smallest;
    }
    return res;
}

int heap_empty(MinHeap *h) {
    return h->size == 0;
}

