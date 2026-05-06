#ifndef FM_ARENA_H
#define FM_ARENA_H

#include <stdalign.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/mman.h>

typedef struct fm_arena_s fm_arena_s;
typedef uint32_t          fm_arena_off_t;

#define FM_ARENA_OFF_NULL 0

// lifetime
int  fm_arena_create(size_t size, fm_arena_s **out_a);
void fm_arena_destroy(fm_arena_s **a);

// allocation
void           fm_arena_reset(fm_arena_s *a);
fm_arena_off_t fm_arena_alloc(fm_arena_s *a, size_t size, size_t align);
void          *fm_arena_deref(const fm_arena_s *a, fm_arena_off_t offset, size_t size);

// checkpointing
fm_arena_off_t fm_arena_save(const fm_arena_s *a);
int            fm_arena_restore(fm_arena_s *a, fm_arena_off_t checkpoint);

#endif // !FM_ARENA_H

#ifdef FM_ARENA_IMPLEMENTATION

struct fm_arena_s {
    void    *data;
    uint32_t size;
    uint32_t used;
};

// lifetime

int fm_arena_create(size_t size, fm_arena_s **out_a) {
    fm_arena_s *a = calloc(1, sizeof(*a));
    if (!a)
        return 1;

    a->size = size > 8 ? size : 8;
    a->data =
        mmap(NULL, a->size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (a->data == MAP_FAILED)
        return -1;

    a->used = 8;

    *out_a = a;
    return 0;
}

void fm_arena_destroy(fm_arena_s **a) {
    if (!a)
        return;

    if ((*a)->data)
        munmap((*a)->data, (*a)->size);

    *a = NULL;
}

// allocation

void fm_arena_reset(fm_arena_s *a) {
    a->used = 8;
}

fm_arena_off_t fm_arena_alloc(fm_arena_s *a, size_t size, size_t align) {
    if (align == 0)
        align = alignof(max_align_t);

    if ((align & (align - 1)) != 0) {
        return FM_ARENA_OFF_NULL;
    }

    uintptr_t current = (uintptr_t) ((char *) a->data + a->used);
    uintptr_t aligned = (current + (align - 1)) & ~(uintptr_t) (align - 1);
    size_t    padding = aligned - current;

    if (a->used + padding + size > a->size) {
        return FM_ARENA_OFF_NULL;
    }

    a->used += padding;

    fm_arena_off_t off = a->used;

    a->used += size;

    return off;
}

void *fm_arena_deref(const fm_arena_s *a, fm_arena_off_t offset, size_t size) {
    if (offset == FM_ARENA_OFF_NULL || offset > a->used || size > a->used - offset)
        return NULL;

    return (char *) a->data + offset;
}

// checkpointing

fm_arena_off_t fm_arena_save(const fm_arena_s *a) {
    return a->used;
}

int fm_arena_restore(fm_arena_s *a, fm_arena_off_t checkpoint) {
    if (checkpoint < 8)
        checkpoint = 8;

    if (checkpoint <= a->used) {
        a->used = checkpoint;
        return 0;
    }

    return 1;
}

#endif // !FM_ARENA_IMPLEMENTATION
