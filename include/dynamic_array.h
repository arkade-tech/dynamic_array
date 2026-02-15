#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include <stddef.h>
#include <stdbool.h>

typedef enum {
    DA_OK = 0,
    DA_ERR_OOM,
    DA_ERR_BOUNDS,
    DA_ERR_BADARG
} da_status_t;

typedef struct {
    size_t len;
    size_t cap;
    size_t elem_size;
    unsigned char *data;
} dynamic_array_t;

da_status_t da_init(dynamic_array_t *da, size_t elem_size);
void        da_free(dynamic_array_t *da);
da_status_t da_reserve(dynamic_array_t *da, size_t new_cap);
da_status_t da_shrink_to_fit(dynamic_array_t *da);
void        da_clear(dynamic_array_t *da);

void       *da_at(dynamic_array_t *da, size_t idx);
const void *da_at_const(const dynamic_array_t *da, size_t idx);
da_status_t da_get(const dynamic_array_t *da, size_t idx, void *out_elem);
da_status_t da_set(dynamic_array_t *da, size_t idx, const void *elem);

da_status_t da_push_back(dynamic_array_t *da, const void *elem);
da_status_t da_pop_back(dynamic_array_t *da, void *out_elem);
da_status_t da_insert(dynamic_array_t *da, size_t idx, const void *elem);
da_status_t da_erase(dynamic_array_t *da, size_t idx);
da_status_t da_resize(dynamic_array_t *da, size_t new_len, const void *fill_elem);

#endif
