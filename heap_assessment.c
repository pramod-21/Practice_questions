#include <stdio.h>
#include <stdlib.h>

#define MAX_HEAP 1000

typedef struct {
    int data[MAX_HEAP];
    int size;
} MinHeap;

// --- Heap utility functions ---
void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void heapify_up(MinHeap *heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap->data[parent] > heap->data[index]) {
            swap(&heap->data[parent], &heap->data[index]);
            index = parent;
        } else {
            break;
        }
    }
}

void heapify_down(MinHeap *heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->data[left] < heap->data[smallest])
        smallest = left;
    if (right < heap->size && heap->data[right] < heap->data[smallest])
        smallest = right;

    if (smallest != index) {
        swap(&heap->data[index], &heap->data[smallest]);
        heapify_down(heap, smallest);
    }
}

// --- Insert into min-heap ---
void insert(MinHeap *heap, int value) {
    if (heap->size >= MAX_HEAP) {
        printf("Heap full!\n");
        return;
    }
    heap->data[heap->size] = value;
    heapify_up(heap, heap->size);
    heap->size++;
}

// --- Extract minimum ---
int extract_min(MinHeap *heap) {
    if (heap->size <= 0) {
        printf("Heap empty!\n");
        return -1;
    }
    int min_val = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    heapify_down(heap, 0);
    return min_val;
}

// --- Print current heap ---
void print_heap(MinHeap *heap) {
    printf("Heap: ");
    for (int i = 0; i < heap->size; i++) {
        printf("%d ", heap->data[i]);
    }
    printf("\n");
}

// --- Main Program ---
int main() {
    MinHeap heap;
    heap.size = 0;

    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    int num;
    while (fscanf(fp, "%d", &num) == 1) {
        insert(&heap, num);
    }
    fclose(fp);

    printf("Initial heap:\n");
    print_heap(&heap);

    printf("\nExtracting 5 smallest elements:\n");
    for (int i = 0; i < 5 && heap.size > 0; i++) {
        int smallest = extract_min(&heap);
        printf("Extracted: %d\n", smallest);
        print_heap(&heap);
    }

    return 0;
}

