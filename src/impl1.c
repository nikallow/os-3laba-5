#include "contract.h"

#include <errno.h>
#include <stdbool.h>

static bool is_prime(int number) {
    if (number < 2) {
        return false;
    }

    for (int divisor = 2; divisor < number; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }

    return true;
}

int PrimeCount(int A, int B) {
    if (A < 1 || A > B) {
        errno = EINVAL;
        return -1;
    }

    int count = 0;
    for (int number = A;; ++number) {
        if (is_prime(number)) {
            ++count;
        }
        if (number == B) {
            break;
        }
    }

    return count;
}

int *Sort(int *array, size_t size) {
    if (array == NULL && size != 0) {
        errno = EINVAL;
        return NULL;
    }

    for (size_t end = size; end > 1; --end) {
        bool swapped = false;
        for (size_t i = 1; i < end; ++i) {
            if (array[i - 1] > array[i]) {
                int temp = array[i - 1];
                array[i - 1] = array[i];
                array[i] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }

    return array;
}
