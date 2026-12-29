/* 0601DDF0: files on the disc are packed: unpacking several, now or when there is time */

typedef struct { void *from, *to; } Packed;

typedef struct {
    char busy, unknown_01;
    char in, out;               /* where the next is put, and where the first is */
    long unknown_04[6];
    Packed list[128];           /* 1C */
} Unpacking;

extern Unpacking unpacking;
int unpack_0601DEB4(void *from, void *to);

int unpack_all(Packed *p)
{
    int n = 0;
    void *from;

    while ((from = p->from) != 0) {
        n += unpack_0601DEB4(from, p->to);
        p++;
    }
    return n;
}

int unpack_later(void *from, void *to)
{
    Unpacking *u = &unpacking;
    int next = u->in;
    Packed *p = &u->list[next];

    next++;
    next &= 127;
    if (next != u->out) {
        p->from = from;
        p->to = to;
        u->in = next;
        u->busy = 1;
        return 1;
    }
    return 0;
}

int unpack_all_later(Packed *from)
{
    Unpacking *u = &unpacking;
    int i = u->in;
    int end = u->out;
    int n = 0;
    Packed *to;
    void *what;

    end--;
    end &= 127;
    while ((what = from->from) != 0 && i != end) {
        to = &u->list[i];
        to->from = what;
        to->to = from->to;
        i++;
        i &= 127;
        from++;
        n++;
        u->busy = 1;
    }
    u->in = i;
    return n;
}
