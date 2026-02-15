#include "dynamic_array.h"
#include <stdlib.h>
#include <string.h>

static da_status_t da_grow_if_needed(dynamic_array_t *da, size_t want_len) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;
    if (want_len <= da->cap) return DA_OK;

    size_t new_cap = (da->cap == 0) ? 4 : da->cap;
    while (new_cap < want_len) {
        size_t next = new_cap * 2;
        if (next < new_cap) return DA_ERR_OOM;
        new_cap = next;
    }
    return da_reserve(da, new_cap);
}

da_status_t da_init(dynamic_array_t *da, size_t elem_size) {
    if (!da || elem_size == 0) return DA_ERR_BADARG;
    da->len = 0;
    da->cap = 0;
    da->elem_size = elem_size;
    da->data = NULL;
    return DA_OK;
}

void da_free(dynamic_array_t *da) {
    if (!da) return;
    free(da->data);
    da->data = NULL;
    da->len = 0;
    da->cap = 0;
    da->elem_size = 0;
}

da_status_t da_reserve(dynamic_array_t *da, size_t new_cap) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;
    if (new_cap <= da->cap) return DA_OK;

    size_t bytes = new_cap * da->elem_size;
    if (new_cap != 0 && bytes / new_cap != da->elem_size) return DA_ERR_OOM;

    void *p = realloc(da->data, bytes);
    if (!p) return DA_ERR_OOM;

    da->data = (unsigned char *)p;
    da->cap = new_cap;
    return DA_OK;
}

da_status_t da_shrink_to_fit(dynamic_array_t *da) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;
    if (da->len == da->cap) return DA_OK;

    if (da->len == 0) {
        free(da->data);
        da->data = NULL;
        da->cap = 0;
        return DA_OK;
    }

    size_t bytes = da->len * da->elem_size;
    if (bytes / da->len != da->elem_size) return DA_ERR_OOM;

    void *p = realloc(da->data, bytes);
    if (!p) return DA_ERR_OOM;

    da->data = (unsigned char *)p;
    da->cap = da->len;
    return DA_OK;
}

void da_clear(dynamic_array_t *da) {
    if (!da) return;
    da->len = 0;
}

static inline unsigned char *ptr_at(dynamic_array_t *da, size_t idx) {
    return da->data + idx * da->elem_size;
}

static inline const unsigned char *ptr_at_c(const dynamic_array_t *da, size_t idx) {
    return da->data + idx * da->elem_size;
}

void *da_at(dynamic_array_t *da, size_t idx) {
    if (!da || da->elem_size == 0 || idx >= da->len) return NULL;
    return (void *)ptr_at(da, idx);
}

const void *da_at_const(const dynamic_array_t *da, size_t idx) {
    if (!da || da->elem_size == 0 || idx >= da->len) return NULL;
    return (const void *)ptr_at_c(da, idx);
}

da_status_t da_get(const dynamic_array_t *da, size_t idx, void *out_elem) {
    if (!da || !out_elem || da->elem_size == 0) return DA_ERR_BADARG;
    if (idx >= da->len) return DA_ERR_BOUNDS;
    memcpy(out_elem, ptr_at_c(da, idx), da->elem_size);
    return DA_OK;
}

da_status_t da_set(dynamic_array_t *da, size_t idx, const void *elem) {
    if (!da || !elem || da->elem_size == 0) return DA_ERR_BADARG;
    if (idx >= da->len) return DA_ERR_BOUNDS;
    memcpy(ptr_at(da, idx), elem, da->elem_size);
    return DA_OK;
}

da_status_t da_push_back(dynamic_array_t *da, const void *elem) {
    if (!da || !elem || da->elem_size == 0) return DA_ERR_BADARG;

    da_status_t st = da_grow_if_needed(da, da->len + 1);
    if (st != DA_OK) return st;

    memcpy(ptr_at(da, da->len), elem, da->elem_size);
    da->len += 1;
    return DA_OK;
}

da_status_t da_pop_back(dynamic_array_t *da, void *out_elem) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;
    if (da->len == 0) return DA_ERR_BOUNDS;

    size_t idx = da->len - 1;
    if (out_elem) memcpy(out_elem, ptr_at(da, idx), da->elem_size);
    da->len -= 1;
    return DA_OK;
}

da_status_t da_insert(dynamic_array_t *da, size_t idx, const void *elem) {
    if (!da || !elem || da->elem_size == 0) return DA_ERR_BADARG;
    if (idx > da->len) return DA_ERR_BOUNDS;

    da_status_t st = da_grow_if_needed(da, da->len + 1);
    if (st != DA_OK) return st;

    if (idx < da->len) {
        memmove(ptr_at(da, idx + 1), ptr_at(da, idx), (da->len - idx) * da->elem_size);
    }
    memcpy(ptr_at(da, idx), elem, da->elem_size);
    da->len += 1;
    return DA_OK;
}

da_status_t da_erase(dynamic_array_t *da, size_t idx) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;
    if (idx >= da->len) return DA_ERR_BOUNDS;

    if (idx + 1 < da->len) {
        memmove(ptr_at(da, idx), ptr_at(da, idx + 1), (da->len - idx - 1) * da->elem_size);
    }
    da->len -= 1;
    return DA_OK;
}

da_status_t da_resize(dynamic_array_t *da, size_t new_len, const void *fill_elem) {
    if (!da || da->elem_size == 0) return DA_ERR_BADARG;

    if (new_len <= da->len) {
        da->len = new_len;
        return DA_OK;
    }

    da_status_t st = da_grow_if_needed(da, new_len);
    if (st != DA_OK) return st;

    for (size_t i = da->len; i < new_len; ++i) {
        unsigned char *dst = ptr_at(da, i);
        if (fill_elem) {
            memcpy(dst, fill_elem, da->elem_size);
        } else {
            memset(dst, 0, da->elem_size);
        }
    }
    da->len = new_len;
    return DA_OK;
}
