/* 060301FC: what is drawn is sorted by its depth, five bits at a time, the far ones first; then VDP1's commands are linked
   in that order. */

#include "drawing.h"

typedef struct {
    Entry *first;
    Entry *last;                        /* the bucket itself, if it's empty */
} Bucket;

extern unsigned short *first_link;
extern unsigned short last_link;

void empty_buckets(Bucket *b)
{
    int n = 32;

    while (n--) {
        b->last = (Entry *)b;
        b++;
    }
}

/* by the lowest bits; both processors' entries */
void fill_buckets(Entry *a, int n, Entry *b, int m, Bucket *to)
{
    Bucket *t;

    while (n--) {
        t = &to[a->depth & 31];
        t->last->next = a;
        t->last = a;
        a++;
    }
    while (m--) {
        t = &to[b->depth & 31];
        t->last->next = b;
        t->last = b;
        b++;
    }
}

/* by higher ones */
void fill_again(Entry *e, int n, Bucket *to, int shift)
{
    Bucket *t;

    while (n--) {
        t = &to[e->depth >> shift & 31];
        t->last->next = e;
        t->last = e;
        e = e->next;
    }
}

Entry *join_buckets(Bucket *b)
{
    Bucket *before;
    Entry *first;
    int n = 32;

    b += 32;
    while (n--) {
        b--;
        if (b->last == (Entry *)b) continue;
        before = b;
        first = b->first;
        break;
    }
    while (n--) {
        b--;
        if (b->last == (Entry *)b) continue;
        before->last->next = b->first;
        before = b;
    }
    before->last->next = 0;
    return first;
}

void link_commands(Entry *e)
{
    *first_link = e->first;
    while (e->next) {
        COMMAND(e->last)->link = e->next->first;
        e = e->next;
    }
    COMMAND(e->last)->link = last_link;
}
