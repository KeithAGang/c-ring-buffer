#include "pool.h"

void pool_init(Pool *p) {
    for (u32 i = 0; i < POOL_SIZE; i++) {
        p->slots[i].next_free = i + 1;
    }
    p->slots[POOL_SIZE - 1].next_free = INVALID_HANDLE;
    p->free_head = 0;
}

u32 pool_alloc(Pool *p) {
    u32 head = atomic_load_explicit(&p->free_head, memory_order_acquire);

    while (head != INVALID_HANDLE) {
        u32 next = p->slots[head].next_free;

        // try to swap free_head from head → next
        // if free_head still equals head, do it and return head
        // if not, head gets updated to the current value, loop retries
        if (atomic_compare_exchange_weak_explicit(
                &p->free_head, &head, next,
                memory_order_acq_rel, memory_order_acquire)) {
            return head;   // we won the slot
        }
        // CAS failed — head now holds the current free_head, retry
    }
    return INVALID_HANDLE;   // pool empty
}

Message *pool_get(Pool *p, u32 handle) {
    return &p->slots[handle].data;
}

void pool_free(Pool *p, u32 handle) {
    u32 head = atomic_load_explicit(&p->free_head, memory_order_relaxed);

    do {
        p->slots[handle].next_free = head;   // point our slot at current head
    } while (!atomic_compare_exchange_weak_explicit(
                 &p->free_head, &head, handle,
                 memory_order_release, memory_order_relaxed));
}
