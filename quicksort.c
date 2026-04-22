#include "datatypes.h"
#include<stdio.h>
void swap(struct p_error* a, struct p_error* b) {
    struct p_error t = *a;
    *a = *b;
    *b = t;
}

/* This function takes the last element as pivot, places
   the pivot element at its correct position in sorted
   array, and places all smaller to left and all greater to right.
*/
int partition(struct p_error arr[], int low, int high) {
    struct p_error pivot = arr[high]; // Choosing the last element as pivot
    int i = (low - 1);    // Index of smaller element

    for (int j = low; j <= high - 1; j++) {
        // If current element is smaller than the pivot
        if (arr[j].error < pivot.error) {
            i++; 
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}
void quickSort(struct p_error arr[], int low, int high) {
    if (low < high) {
        // pi is partitioning index, arr[p] is now at right place
        int pi = partition(arr, low, high);

        // Separately sort elements before partition and after partition
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Helper function to print the array
void printArray(struct p_error arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i].error);
    printf("\n");
}
