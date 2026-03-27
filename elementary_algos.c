#include <stdio.h>

int main() {
    // make an array of ints to be bubbles  orted
    int array[] = {5, 2, 9, 1, 5, 6, 3, 4, 8, 7, 0, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    int n = sizeof(array) / sizeof(array[0]);

    bubbleSort(array, n);
    selectionSort(array, n);
    insertionSort(array, n);
    return 0;
}

void bubbleSort(int arr[], int n) {
    // bubble sort
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    
}

void selectionSort(int arr[], int n) {
    int min_idx;
    for (int i = 0; i < n - 1; i++) {
        min_idx = i;
        for (int j = i + 1; j < n - 1; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
    }
    // sexion sort
}

void insertionSort(int arr[], int n) {
    // insertion sort
    for (int i = 0; i < n; i++) {
        // current key to be compared
        int current = arr[i];
        // previous element
        int j = i - 1;
        // shift as long as previous element is greater than current elem, and is shiftable
        while (j >= 0 && arr[j] > current) {
            // previous element gets moved to the left
            arr[j + 1] = arr[j];
            // shifting pointer moves left
            j--;
        }
        // current element gets placed in the correct position
        arr[j + 1] = current;
    }
}