/* Steps of something that counts: what each kind does with its count. */
typedef struct {
    short flags;                /* 2: leave it */
    short next;                 /* 02 */
    short now;                  /* 04 */
    short f6;
    short kind;                 /* 08 */
    short fA;
    short fC;                   /* 0C */
} Counter;

typedef struct { long f0[6]; unsigned long pressed, repeated; } Pad;
extern Pad ram_06081FD8;
extern unsigned long ram_06082358;

void counter_06011DBC(Counter *p)
{
    if (p->now != p->next) {
        p->now = p->next;
        p->next = 0;
        p->fC = 0;
    }
}

void counter_06011DE0(Counter *p)
{
    if (p->now < p->next) {
        p->now = p->next;
        p->next = 0;
        p->fC = 0;
    }
}

void counter_06011E04(Counter *p)
{
    if (p->flags & 2) {
    } else {
        p->now = p->next;
        p->next = 0;
    }
}

void counter_06011E1E(Counter *p)
{
    if (p->now < p->next) {
        p->now = p->next;
        p->next = 0;
        p->fC = 0;
    }
    if (p->flags & 2) {
    } else {
        p->now = p->next;
        p->next = 0;
    }
}

void counter_06011E56(Counter *p)
{
    if (p->flags & 2) {
    } else {
        p->now++;
    }
}

void counter_06011E6E(Counter *p)
{
    if (p->flags & 2) {
    } else {
        p->now = 0;
        p->next = 0;
    }
}

void counter_06011E8A(Counter *p)
{
}

void counter_0601226C(Counter *p)
{
    Pad *q;
    unsigned long *m;
    unsigned long mask;

    if (p->kind == 4) {
        m = &ram_06082358;
        q = &ram_06081FD8;
        mask = *m;
        if ((q->pressed & mask) | (q->repeated & mask)) p->now++;
    }
    if (p->flags & 2) {
    } else {
        p->now = p->next;
    }
}

void counter_060122BC(Counter *p)
{
    Pad *q;
    unsigned long *m;
    unsigned long mask;

    if (p->kind == 8) {
        m = &ram_06082358;
        q = &ram_06081FD8;
        mask = *m;
        if ((q->pressed & mask) | (q->repeated & mask)) p->now++;
    }
    if (p->flags & 2) {
    } else {
        p->now = p->next;
    }
}
