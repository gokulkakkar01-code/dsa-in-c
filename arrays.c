/*
 * arrays.c - Array operations and searching
 *
 * Demonstrates:
 *   - Traversal, insertion and deletion in a fixed-capacity array
 *   - Linear search  (works on any array)
 *   - Binary search  (needs a sorted array)
 *
 * Compile: gcc -std=c11 -Wall -Wextra arrays.c -o arrays
 * Run:     ./arrays
 */

#include <stdio.h>

#define CAPACITY 10

/* Print the first `size` elements. */
static void print_array(const int arr[], int size)
{
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i + 1 < size) ? ", " : "");
    }
    printf("]\n");
}

/*
 * Insert `value` at `index`, shifting elements right.
 * Returns the new size, or -1 if the array is full / index is invalid.
 */
static int insert_at(int arr[], int size, int index, int value)
{
    if (size >= CAPACITY || index < 0 || index > size) {
        return -1;
    }
    for (int i = size; i > index; i--) {
        arr[i] = arr[i - 1];
    }
    arr[index] = value;
    return size + 1;
}

/*
 * Delete the element at `index`, shifting elements left.
 * Returns the new size, or -1 if index is invalid.
 */
static int delete_at(int arr[], int size, int index)
{
    if (index < 0 || index >= size) {
        return -1;
    }
    for (int i = index; i + 1 < size; i++) {
        arr[i] = arr[i + 1];
    }
    return size - 1;
}

/* Linear search: check every element. Returns index or -1. O(n) */
static int linear_search(const int arr[], int size, int key)
{
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

/*
 * Binary search: repeatedly halve the search range.
 * Requires a sorted array. Returns index or -1. O(log n)
 */
static int binary_search(const int arr[], int size, int key)
{
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2; /* avoids overflow vs (low+high)/2 */
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            low = mid + 1;  /* key is in the right half */
        } else {
            high = mid - 1; /* key is in the left half */
        }
    }
    return -1;
}

int main(void)
{
    int arr[CAPACITY] = {10, 20, 30, 40, 50};
    int size = 5;

    printf("Initial array: ");
    print_array(arr, size);

    /* Insert 25 at index 2 (between 20 and 30). */
    size = insert_at(arr, size, 2, 25);
    printf("After inserting 25 at index 2: ");
    print_array(arr, size);

    /* Delete the element at index 4 (40). */
    size = delete_at(arr, size, 4);
    printf("After deleting index 4: ");
    print_array(arr, size);

    /* Linear search works even if the array is not sorted. */
    int key = 30;
    int idx = linear_search(arr, size, key);
    printf("Linear search for %d: %s", key,
           (idx >= 0) ? "found at index " : "not found\n");
    if (idx >= 0) {
        printf("%d\n", idx);
    }

    /* Binary search needs sorted data - the array above is sorted. */
    key = 50;
    idx = binary_search(arr, size, key);
    printf("Binary search for %d: %s", key,
           (idx >= 0) ? "found at index " : "not found\n");
    if (idx >= 0) {
        printf("%d\n", idx);
    }

    key = 99;
    idx = binary_search(arr, size, key);
    printf("Binary search for %d: %s\n", key,
           (idx >= 0) ? "found" : "not found");

    return 0;
}
