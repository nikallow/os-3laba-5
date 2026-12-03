#include "cli.h"

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

struct Library {
    void *handle;
    struct Contract contract;
};

static bool close_library(void *handle) {
    if (dlclose(handle) != 0) {
        fprintf(stderr, "dlclose: %s\n", dlerror());
        return false;
    }
    return true;
}

static void *load_symbol(void *handle, const char *name) {
    dlerror();
    void *symbol = dlsym(handle, name);
    const char *error = dlerror();
    if (error != NULL) {
        fprintf(stderr, "dlsym %s: %s\n", name, error);
        return NULL;
    }
    if (symbol == NULL) {
        fprintf(stderr, "dlsym %s: null function address\n", name);
    }
    return symbol;
}

static bool open_library(const char *path, struct Library *library) {
    void *handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (handle == NULL) {
        fprintf(stderr, "dlopen %s: %s\n", path, dlerror());
        return false;
    }

    void *prime_count = load_symbol(handle, "PrimeCount");
    void *sort = load_symbol(handle, "Sort");
    if (prime_count == NULL || sort == NULL) {
        close_library(handle);
        return false;
    }

    // POSIX permits converting dlsym results to the corresponding function pointers.
    *library = (struct Library){
        .handle = handle,
        .contract = {
            .prime_count = __extension__ (PrimeCountFn)prime_count,
            .sort = __extension__ (SortFn)sort,
        },
    };
    return true;
}

int main(void) {
    const char *paths[] = {"./libimpl1.so", "./libimpl2.so"};
    size_t current = 0;
    struct Library library;

    if (!open_library(paths[current], &library)) {
        return EXIT_FAILURE;
    }

    fprintf(stderr, "Loaded: %s\n", paths[current]);

    enum CliResult result;
    while ((result = run_cli(&library.contract, true)) == CLI_SWITCH) {
        size_t next = 1 - current;
        struct Library replacement;
        if (!open_library(paths[next], &replacement)) {
            continue;
        }

        if (!close_library(library.handle)) {
            close_library(replacement.handle);
            return EXIT_FAILURE;
        }

        library = replacement;
        current = next;
        fprintf(stderr, "Loaded: %s\n", paths[current]);
    }

    bool closed = close_library(library.handle);
    return result == CLI_EOF && closed ? EXIT_SUCCESS : EXIT_FAILURE;
}
