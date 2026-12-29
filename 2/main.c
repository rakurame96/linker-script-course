/*
 * Author: Rakuram
 * C Code and allocation in memory
 */

int initialised_global = 2;
int uninitialised_global[4];

static int static_uninitialised_global;
static int static_initialised_global = 3;

void foo() {
    int local_variable = 4;

    static int static_uninitialised_local_variable;
    static int static_initialised_local_variable = 5;

    return;
}

