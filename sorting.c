/*
 * sorting.c - Bubble, insertion, merge and quick sort
 *
 * Each algorithm sorts a copy of the same demo array so the
 * results (and comparison counts) can be compared fairly.
 *
 *   Bubble / insertion : O(n^2) - simple, fine for small n
 *   Merge / quick      : O(n log n) average - divide and conquer
 *
 * Compile: gcc -std=c11 -Wall -Wextra sorting.c -o sorting
 * Run:     ./sorting
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_array(const int arr[], int size)
{
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i + 1 < size) ? ", " : "");
    }
    printf("]");
}

static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
 * Bubble sort: repeatedly swap neighbouring out-of-order pairs.
 * The largest unsorted element "bubbles" to the end each pass.
 * Early exit if a pass makes no swaps (already sorted).
 * Returns the number of comparisons made.
 */
static long bubble_sort(int arr[], int size)
{
    long comparisons = 0;
    for (int i = 0; i < size - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < size - 1 - i; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return comparisons;
}

/*
 * Insertion sort: grow a sorted prefix one element at a time,
 * shifting larger elements right to make room.
 * Fast on nearly-sorted data. Returns comparisons made.
 */
static long insertion_sort(int arr[], int size)
{
    long comparisons = 0;
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (arr[j] <= key) {
                break;
            }
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    return comparisons;
}

/* Merge two sorted halves arr[low..mid] and arr[mid+1..high]. */
static void merge(int arr[], int tmp[], int low, int mid, int high,
                  long *comparisons)
{
    int i = low;     /* cursor in left half */
    int j = mid + 1; /* cursor in right half */
    int k = low;     /* cursor in tmp */

    while (i <= mid && j <= high) {
        (*comparisons)++;
        if (arr[i] <= arr[j]) { /* <= keeps the sort stable */
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        tmp[k++] = arr[i++];
    }
    while (j <= high) {
        tmp[k++] = arr[j++];
    }
    for (int t = low; t <= high; t++) {
        arr[t] = tmp[t];
    }
}

static void merge_sort_rec(int arr[], int tmp[], int low, int high,
                           long *comparisons)
{
    if (low >= high) {
        return;
    }
    int mid = low + (high - low) / 2;
    merge_sort_rec(arr, tmp, low, mid, comparisons);
    merge_sort_rec(arr, tmp, mid + 1, high, comparisons);
    merge(arr, tmp, low, mid, high, comparisons);
}

/*
 * Merge sort: split in half, sort each half, merge.
 * Always O(n log n), but needs O(n) extra space for tmp.
 */
static long merge_sort(int arr[], int size)
{
    int *tmp = malloc((size_t)size * sizeof *tmp);
    if (tmp == NULL) {
        fprintf(stderr, "Out of memory\n");
        exit(EXIT_FAILURE);
    }
    long comparisons = 0;
    merge_sort_rec(arr, tmp, 0, size - 1, &comparisons);
    free(tmp);
    return comparisons;
}

/*
 * Partition around the last element (pivot): everything smaller
 * goes left of it, everything larger to the right. Returns the
 * pivot's final index.
 */
static int partition(int arr[], int low, int high, long *comparisons)
{
    int pivot = arr[high];
    int i = low - 1; /* last index known to hold a value < pivot */

    for (int j = low; j < high; j++) {
        (*comparisons)++;
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

static void quick_sort_rec(int arr[], int low, int high, long *comparisons)
{
    if (low >= high) {
        return;
    }
    int p = partition(arr, low, high, comparisons);
    quick_sort_rec(arr, low, p - 1, comparisons);
    quick_sort_rec(arr, p + 1, high, comparisons);
}

/*
 * Quick sort: partition around a pivot, then sort each side.
 * O(n log n) average, O(n^2) worst case (e.g. sorted input with
 * last-element pivot), but sorts in place.
 */
static long quick_sort(int arr[], int size)
{
    long comparisons = 0;
    quick_sort_rec(arr, 0, size - 1, &comparisons);
    return comparisons;
}

int main(void)
{
    int original[] = {64, 25, 12, 22, 11, 90, 45, 33, 7, 58};
    int size = (int)(sizeof original / sizeof original[0]);
    int work[sizeof original / sizeof original[0]];

    printf("Original: ");
    print_array(original, size);
    printf("\n\n");

    /* Each sort gets a fresh copy of the same input. */
    struct {
        const char *name;
        long (*sort)(int[], int);
    } algorithms[] = {
        {"Bubble sort   ", bubble_sort},
        {"Insertion sort", insertion_sort},
        {"Merge sort    ", merge_sort},
        {"Quick sort    ", quick_sort},
    };
    int algo_count = (int)(sizeof algorithms / sizeof algorithms[0]);

    for (int i = 0; i < algo_count; i++) {
        memcpy(work, original, sizeof original);
        long comparisons = algorithms[i].sort(work, size);
        printf("%s: ", algorithms[i].name);
        print_array(work, size);
        printf("  (%ld comparisons)\n", comparisons);
    }

    printf("\nNote: on this small input the counts are close.\n"
           "As n grows, merge/quick sort's O(n log n) pulls far\n"
           "ahead of bubble/insertion sort's O(n^2).\n");

    return 0;
}
