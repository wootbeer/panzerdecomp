/* Copying memory, and copies put off until the next vertical blank. */
typedef struct { long from, to, size, mode, add, start; } Transfer;
typedef struct { short *from, *to; int n; } Copy;
typedef struct { int last, done; Copy list[16]; } Copies;

extern Copies copies;

void copy_bytes(char *from, char *to, int n)
{
    while (n--) {
        *to = *from;
        from++;
        to++;
    }
}

void copy_words(short *from, short *to, int n)
{
    while (n--) {
        *to = *from;
        from++;
        to++;
    }
}

void copy_longs(long *from, long *to, int n)
{
    while (n--) {
        *to = *from;
        from++;
        to++;
    }
}

void copy_quads(long *from, long *to, int n)
{
    while (n--) {
        to[0] = from[0];
        to[1] = from[1];
        to[2] = from[2];
        to[3] = from[3];
        from += 4;
        to += 4;
    }
}

void set_transfer(Transfer *t, long mode, long from, long to, long size)
{
    t->from = from;
    t->to = to;
    t->size = size;
    t->mode = mode;
    t->start = 7;
    t->add = 0x101;
}

void clear_copies(void)
{
    copies.last = copies.done = 0;
}

int copy_later(short *from, short *to, int n)
{
    int k = copies.last;
    Copy *c;

    k++;
    k &= 15;
    if (k != copies.done) {
        c = &copies.list[(unsigned char)k];
        c->from = from;
        c->to = to;
        c->n = n;
        copies.last = k;
        return 1;
    }
    return 0;
}

void do_copies(void)
{
    int last = copies.last, k = copies.done;
    Copy *c;

    if (last != k) {
        do {
            k++;
            k &= 15;
            c = &copies.list[(unsigned char)k];
            copy_words(c->from, c->to, c->n);
        } while (last != k);
        copies.done = k;
    }
}
