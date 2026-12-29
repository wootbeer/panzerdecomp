/* Pairs of values that wait, in a ring of 128. */
typedef struct { long what, how; } Pair;
typedef struct {
    char any;                   /* 00: something was put in */
    char f1, last, first;       /* 02, 03 */
    long f4[6];
    Pair ring[128];             /* 1C */
} Queue;
extern Queue ram_0607FD48;
long sub_0601DEB4(long what, long how);

long put_all_0601DDF0(Pair *p)
{
    long n = 0;
    long what;

    while (what = p->what) {
        n += sub_0601DEB4(what, p->how);
        p++;
    }
    return n;
}

int put_0601DE1A(long what, long how)
{
    Queue *q = &ram_0607FD48;
    int last = q->last;
    Pair *p = &q->ring[last];

    last++;
    last &= 127;
    if (last != q->first) {
        p->what = what;
        p->how = how;
        q->last = last;
        q->any = 1;
        return 1;
    }
    return 0;
}

int put_list_0601DE58(Pair *from)
{
    Queue *q = &ram_0607FD48;
    int n;
    int last = q->last;
    int end = q->first;
    Pair *p;
    long what;

    n = 0;
    end--;
    end &= 127;
    while ((what = from->what) && last != end) {
        p = &q->ring[last];
        p->what = what;
        p->how = from->how;
        last++;
        last &= 127;
        from++;
        n++;
        q->any = 1;
    }
    q->last = last;
    return n;
}
