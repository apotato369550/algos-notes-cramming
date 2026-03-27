#include <stdio.h>

int main() {
    int array[] = {5, 2, 9, 1, 5, 6, 3, 4, 8, 7, 0, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
    int n = sizeof(array) / sizeof(array[0]);

    tournamentSort(array, n);
    bucketSort(array, n);
    radixSort(array, n);
    return 0;
}

void tournamentSort(int arr[], int n) {
    int tree[2 * n];
    int i;

    // Initialize leaves
    for (i = 0; i < n; i++) {
        tree[n + i] = arr[i];
    }

    // Build tournament tree (min tree)
    for (i = n - 1; i > 0; i--) {
        if (tree[2 * i] < tree[2 * i + 1])
            tree[i] = tree[2 * i];
        else
            tree[i] = tree[2 * i + 1];
    }

    // Extract min repeatedly
    for (i = 0; i < n; i++) {
        int min = tree[1];
        arr[i] = min;

        // Find and replace that leaf with "infinity"
        int pos;
        for (pos = n; pos < 2 * n; pos++) {
            if (tree[pos] == min) break;
        }

        tree[pos] = 999999; // sentinel (acts like infinity)

        // Rebuild path upward
        pos /= 2;
        while (pos > 0) {
            if (tree[2 * pos] < tree[2 * pos + 1])
                tree[pos] = tree[2 * pos];
            else
                tree[pos] = tree[2 * pos + 1];
            pos /= 2;
        }
    }
}


void bucketSort(int arr[], int n) {
    int i, j;

    // Find max
    int max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }

    int bucket[n][n];   // worst case
    int count[n];

    for (i = 0; i < n; i++) count[i] = 0;

    // Distribute into buckets
    for (i = 0; i < n; i++) {
        int idx = (arr[i] * n) / (max + 1);
        bucket[idx][count[idx]++] = arr[i];
    }

    // Sort each bucket (insertion sort)
    for (i = 0; i < n; i++) {
        for (j = 1; j < count[i]; j++) {
            int key = bucket[i][j];
            int k = j - 1;

            while (k >= 0 && bucket[i][k] > key) {
                bucket[i][k + 1] = bucket[i][k];
                k--;
            }
            bucket[i][k + 1] = key;
        }
    }

    // Concatenate
    int index = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < count[i]; j++) {
            arr[index++] = bucket[i][j];
        }
    }
}

void countingSortForRadix(int arr[], int n, int exp) {
    int output[n];
    int count[10] = {0};
    int i;

    // Count digits
    for (i = 0; i < n; i++) {
        count[(arr[i] / exp) % 10]++;
    }

    // Prefix sum
    for (i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    // Build output (stable)
    for (i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    // Copy back
    for (i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

void radixSort(int arr[], int n) {
    int i;

    // Find max
    int max = arr[0];
    for (i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }

    // Do counting sort for each digit
    for (int exp = 1; max / exp > 0; exp *= 10) {
        countingSortForRadix(arr, n, exp);
    }
}