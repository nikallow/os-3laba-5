#include "cli.h"

#include <stdlib.h>

// Keep ordinary linked calls in this program, including the PLT on x86-64.
static int linked_prime_count(int a, int b) {
    return PrimeCount(a, b);
}

static int *linked_sort(int *array, size_t size) {
    return Sort(array, size);
}

int main(void) {
    struct Contract contract = {
        .prime_count = linked_prime_count,
        .sort = linked_sort,
    };

    return run_cli(&contract, false) == CLI_EOF ? EXIT_SUCCESS : EXIT_FAILURE;
}
