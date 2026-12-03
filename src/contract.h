#ifndef CONTRACT_H
#define CONTRACT_H

#include <stddef.h>

// A and B are positive, A <= B. Returns -1 on error (errno is set)
int PrimeCount(int A, int B);

// Sorts size elements in place in ascending order and returns array.
// NULL is valid only for size == 0. Otherwise, returns NULL and sets errno to EINVAL.
// The caller owns the array and guarantees that it contains at least size elements.
int *Sort(int *array, size_t size);

typedef int (*PrimeCountFn)(int, int);
typedef int *(*SortFn)(int *, size_t);

#endif
