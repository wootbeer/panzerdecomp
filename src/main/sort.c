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

/* 0603010A: all that is drawn, from both processors */
#pragma inline(clear_entries)
static void clear_entries(Drawn *d)
{
    d->next = d->entries;
    *(unsigned short *)&d->count = 0;
}

void sort_drawn(void)
{
    Bucket buckets[32];
    Entry *e;
    Drawn *d = &drawn, *other = &drawn + 1;
    unsigned long at, end;
    int n;

    at = (unsigned long)d | 0x40000000;
    end = at + sizeof(Drawn);
    at &= ~15;
    do {
        *(long *)at = 0;
        at += 16;
    } while (at < end);
    n = (unsigned short)d->count + (unsigned short)other->count;
    if (n) {
        empty_buckets(buckets);
        fill_buckets(d->entries, (unsigned short)d->count, other->entries, (unsigned short)other->count, buckets);
        e = join_buckets(buckets);
        empty_buckets(buckets);
        fill_again(e, n, buckets, 5);
        e = join_buckets(buckets);
        empty_buckets(buckets);
        fill_again(e, n, buckets, 10);
        link_commands(join_buckets(buckets));
    } else *first_link = last_link;
    *(unsigned short *)&d->commands = 0;
    *(unsigned short *)&other->commands = 0;
    clear_entries(&drawn);
    clear_entries(&drawn + 1);
}
