#include "contract.h"

#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>

int PrimeCount(int A, int B) {
    if (A < 1 || A > B) {
        errno = EINVAL;
        return -1;
    }

    size_t limit = (size_t)B;
    bool *composite = calloc(limit + 1, sizeof(*composite));
    if (composite == NULL) {
        return -1;
    }

    for (size_t p = 2; p <= limit / p; ++p) {
        if (!composite[p]) {
            for (size_t multiple = p * p; multiple <= limit; multiple += p) {
                composite[multiple] = true;
            }
        }
    }

    int count = 0;
    size_t start = A < 2 ? 2 : (size_t)A;
    for (size_t number = start; number <= limit; ++number) {
        if (!composite[number]) {
            ++count;
        }
    }

    free(composite);
    return count;
}

static size_t partition(int *array, size_t left, size_t right) {
    int pivot = array[left + (right - left) / 2];
    size_t i = left;
    size_t j = right;

    for (;;) {
        while (array[i] < pivot) {
            ++i;
        }
        while (array[j] > pivot) {
            --j;
        }
        if (i >= j) {
            return j;
        }

        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
        ++i;
        --j;
    }
}

static void quicksort(int *array, size_t left, size_t right) {
    while (left < right) {
        size_t middle = partition(array, left, right);

        // Recurse into the smaller partition to keep stack usage logarithmic.
        if (middle - left < right - middle) {
            quicksort(array, left, middle);
            left = middle + 1;
        } else {
            quicksort(array, middle + 1, right);
            right = middle;
        }
    }
}

int *Sort(int *array, size_t size) {
    if (array == NULL && size != 0) {
        errno = EINVAL;
        return NULL;
    }

    if (size > 1) {
        quicksort(array, 0, size - 1);
    }
    return array;
}
