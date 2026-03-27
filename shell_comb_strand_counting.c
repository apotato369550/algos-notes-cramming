#include <stdio.h>
#include <stdbool.h>

int main() {
    int array[] = {5, 2, 9, 1, 5, 6, 3, 4, 8, 7, 0, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    int n = sizeof(array) / sizeof(array[0]);
    shellSort(array, n);
    combSort(array, n);
    strandSort(array, n);
    countingSort(array, n);
    return 0;
}

void shellSort(int arr[], int n) {
    // shell sort
    int gap, i, j, temp;
    for (gap = n/2; gap > 0; gap /= 2) {
        for (i = gap; i < n; i++) {
            temp = arr[i];
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }
            arr[j] = temp;
        }
    }
}

void combSort(int arr[], int n) {
    // comb sort
    int gap = n;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = (gap * 10) / 13;
        if (gap < 1)
            gap = 1;
        swapped = false;
        for (int i = 0; i < n - gap; i++) {
            if (arr[i] > arr[i + gap]) {
                int temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
                swapped = true;
            }
        }
    }
}

void strandSort(int arr[], int n) {
    int output[n];
    int out_size = 0;

    while (n > 0) {
        int sub[n];
        int sub_size = 0;

        int i, j = 0;

        // First element always goes to strand
        sub[sub_size++] = arr[0];

        int temp[n];
        int temp_size = 0;

        for (i = 1; i < n; i++) {
            if (arr[i] >= sub[sub_size - 1]) {
                sub[sub_size++] = arr[i];
            } else {
                temp[temp_size++] = arr[i];
            }
        }

        // Merge sub into output (like merge step of merge sort)
        int merged[out_size + sub_size];
        int a = 0, b = 0, k = 0;

        while (a < out_size && b < sub_size) {
            if (output[a] < sub[b]) {
                merged[k++] = output[a++];
            } else {
                merged[k++] = sub[b++];
            }
        }

        while (a < out_size) merged[k++] = output[a++];
        while (b < sub_size) merged[k++] = sub[b++];

        // Copy back to output
        for (i = 0; i < k; i++) {
            output[i] = merged[i];
        }
        out_size = k;

        // Prepare next iteration
        for (i = 0; i < temp_size; i++) {
            arr[i] = temp[i];
        }
        n = temp_size;
    }

    // Copy back to original array
    for (int i = 0; i < out_size; i++) {
        arr[i] = output[i];
    }
}
void countingSort(int arr[], int n) {
    int i;

    // Find max value
    int max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }

    // Count array
    int count[max + 1];
    for (i = 0; i <= max; i++) count[i] = 0;

    // Count occurrences
    for (i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    // Prefix sum (cumulative)
    for (i = 1; i <= max; i++) {
        count[i] += count[i - 1];
    }

    // Output array
    int output[n];

    // Build output (stable: traverse backwards)
    for (i = n - 1; i >= 0; i--) {
        output[count[arr[i]] - 1] = arr[i];
        count[arr[i]]--;
    }

    // Copy back
    for (i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}