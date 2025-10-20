#include <stdio.h>

#define MAX_SIZE 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify for Max-Heap
void heapifyMax(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapifyMax(arr, n, largest);
    }
}

// Insert into Max-Heap
void insertMax(int arr[], int *n, int value) {
    arr[*n] = value;
    int i = *n;
    (*n)++;

    // Fix heap property
    while (i != 0 && arr[(i - 1) / 2] < arr[i]) {
        swap(&arr[i], &arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Extract maximum element
int extractMax(int arr[], int *n) {
    if (*n <= 0)
        return -1;
    if (*n == 1) {
        (*n)--;
        return arr[0];
    }

    int root = arr[0];
    arr[0] = arr[*n - 1];
    (*n)--;

    heapifyMax(arr, *n, 0);
    return root;
}

// Print the heap
void printHeap(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[MAX_SIZE];
    int n = 0;

    insertMax(arr, &n, 10);
    insertMax(arr, &n, 4);
    insertMax(arr, &n, 15);
    insertMax(arr, &n, 2);
    insertMax(arr, &n, 8);

    printf("Max-Heap elements: ");
    printHeap(arr, n);

    printf("Extracted Max: %d\n", extractMax(arr, &n));
    printf("Heap after extraction: ");
    printHeap(arr, n);

    return 0;
}

