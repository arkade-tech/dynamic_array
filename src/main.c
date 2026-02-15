#include "dynamic_array.h"
#include <stdio.h>

static void print_int_da(const dynamic_array_t *da) {
    printf("len=%zu cap=%zu [", da->len, da->cap);
    for (size_t i = 0; i < da->len; ++i) {
        const int *p = (const int *)da_at_const(da, i);
        printf("%s%d", (i ? ", " : ""), p ? *p : 0);
    }
    printf("]\n");
}

int main(void) {
    dynamic_array_t da;
    if (da_init(&da, sizeof(int)) != DA_OK) return 1;

    for (int i = 1; i <= 5; ++i) da_push_back(&da, &i);
    print_int_da(&da);

    int x = 99;
    da_insert(&da, 2, &x);
    print_int_da(&da);

    da_erase(&da, 4);
    print_int_da(&da);

    int last = 0;
    da_pop_back(&da, &last);
    printf("popped=%d\n", last);
    print_int_da(&da);

    da_free(&da);
    return 0;
}
