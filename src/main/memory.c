/* 06020664: memory by the piece. A piece belongs to a task, and is given back when that is over. */
#include "task.h"

typedef struct Piece {
    struct Piece *next;         /* the next of the task's, or the next free one, which is further on in memory */
    unsigned long size;         /* these 8 bytes included */
} Piece;

extern Piece *free_pieces;
void copy_words(void *from, void *to, int n);
void give_back_memory(Task *t, void *m);
void free_memory(Piece *p);

/* the first free piece that is large enough; what is left over stays free */
void *get_memory(Task *t, unsigned long size)
{
    Piece *p, *before, *rest;
    unsigned long n;

    if (size) {
        size = size + 8 + 15 & ~15;
        before = (Piece *)&free_pieces;
        while (p = before->next) {
            if ((n = p->size) >= size) {
                if (n == size) before->next = p->next;
                else {
                    rest = (Piece *)((char *)p + size);
                    rest->next = p->next;
                    rest->size = p->size - size;
                    p->size = size;
                    before->next = rest;
                }
                p->next = t->memory;
                t->memory = p;
                return p + 1;
            }
            before = p;
        }
    }
    return 0;
}

void *get_clear_memory(Task *t, int n, unsigned long size)
{
    void *m;
    long *p;

    size *= n;
    if ((m = get_memory(t, size)) != 0) {
        p = m;
        size += 3;
        size &= ~3;
        size = size >> 2;
        while (size--) *p++ = 0;
    }
    return m;
}

void *resize_memory(Task *t, void *old, unsigned long size)
{
    Piece *p = (Piece *)old - 1, *rest;
    void *m;
    unsigned long n;

    if ((m = get_memory(t, size)) != 0) {
        n = p->size - 8;
        if (size > n) size = n;
        size += 1;
        size &= ~1;
        copy_words(old, m, size >> 1);
        give_back_memory(t, old);
        return m;
    }
    size += 23;
    size &= ~15;
    n = p->size;
    if (n >= size) {
        if (n != size) {
            rest = (Piece *)((char *)p + size);
            rest->next = p->next;
            rest->size = n - size;
            p->size = size;
            free_memory(rest);
        }
        return old;
    }
    return 0;
}

void give_back_memory(Task *t, void *m)
{
    Piece *p, *before;

    if (m) {
        m = (Piece *)m - 1;
        before = (Piece *)&t->memory;
        while ((p = before->next) != m) before = p;
        before->next = p->next;
        free_memory(p);
    }
}

/* puts it back in its place, and joins it with its neighbours */
void free_memory(Piece *p)
{
    Piece *before = (Piece *)&free_pieces, *next;

    while (next = before->next) {
        if (p < next) break;
        before = next;
    }
    if ((char *)p + p->size == (char *)next) {
        p->next = next->next;
        p->size += next->size;
    } else p->next = next;
    if ((char *)before + before->size == (char *)p) {
        before->next = p->next;
        before->size += p->size;
    } else before->next = p;
}
