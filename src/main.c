#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void check(int got, int need) {
    if (got != need)
        exit(EXIT_FAILURE);
}

static void print_result(bool found, int32_t value) {
    if (found)
        printf("%d\n", value);
    else
        printf("none\n");
}

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        int32_t x, res = 0;
        bool found;

        if (strcmp(cmd, "INSERT") == 0) {
            check(scanf("%d", &x), 1);
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            check(scanf("%d", &x), 1);
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            check(scanf("%d", &x), 1);
            printf("%s\n", avlset_exists(set, x) ? "true" : "false");
        } else if (strcmp(cmd, "NEXT") == 0) {
            check(scanf("%d", &x), 1);
            found = avlset_next(set, x, &res);
            print_result(found, res);
        } else if (strcmp(cmd, "PREV") == 0) {
            check(scanf("%d", &x), 1);
            found = avlset_prev(set, x, &res);
            print_result(found, res);
        }
    }
    avlset_destroy(set);
    return status;
}