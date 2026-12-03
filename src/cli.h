#ifndef CLI_H
#define CLI_H

#include "contract.h"

#include <stdbool.h>

struct Contract {
    PrimeCountFn prime_count;
    SortFn sort;
};

enum CliResult {
    CLI_EOF,
    CLI_SWITCH,
    CLI_ERROR
};

enum CliResult run_cli(const struct Contract *contract, bool can_switch);

#endif
