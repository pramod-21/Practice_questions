#include <stdio.h>

#define MAX_SIZE 100

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Heapify for Min-Heap
void heapifyMin(int arr[], int n, int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] < arr[smallest])
        smallest = left;

    if (right < n && arr[right] < arr[smallest])
        smallest = right;

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapifyMin(arr, n, smallest);
    }
}

// Insert into Min-Heap
void insertMin(int arr[], int *n, int value) {
    arr[*n] = value;
    int i = *n;
    (*n)++;

    // Fix heap property
    while (i != 0 && arr[(i - 1) / 2] > arr[i]) {
        swap(&arr[i], &arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// Extract minimum element
int extractMin(int arr[], int *n) {
    if (*n <= 0)
        return -1;
    if (*n == 1) {
        (*n)--;
        return arr[0];
    }

    int root = arr[0];
    arr[0] = arr[*n - 1];
    (*n)--;

    heapifyMin(arr, *n, 0);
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

    insertMin(arr, &n, 10);
    insertMin(arr, &n, 4);
    insertMin(arr, &n, 15);
    insertMin(arr, &n, 2);
    insertMin(arr, &n, 8);

    printf("Min-Heap elements: ");
    printHeap(arr, n);

    printf("Extracted Min: %d\n", extractMin(arr, &n));
    printf("Heap after extraction: ");
    printHeap(arr, n);

    return 0;
}

