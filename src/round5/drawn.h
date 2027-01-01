/* a sprite put down by hand, as large as it looks from there */
typedef struct {
    unsigned short control, link, mode, colour, address, size;
    short xa, ya, xb, yb, xc, yc, xd, yd;
    unsigned short shades, unused;
} Command;
typedef struct { unsigned short size, address; } Picture;
typedef struct { short next, unknown_02, depth; unsigned short first, last, unknown_0a; } Entry;
typedef struct {
    Command *command;                   /* 00 */
    long unknown_04[2];
    short commands;                     /* 0C */
    unsigned short last;
    long unknown_10[3];
    short count, unknown_1e;            /* 1C */
    Entry *next;                        /* 20 */
} Drawn;
extern Drawn drawn;
extern Picture *pictures;
typedef struct { short x, y, wide, high; } Seen;
int see_point(long *at, Seen *on_screen);
int project(long *v, short *to);
#define DRAW_AT(at, seen, which, colour_, size_) { \
        Seen *to; \
        Drawn *d; \
        Command *c; \
        Picture *p; \
 \
        at[0] = size_; \
        at[1] = size_; \
        to = &seen; \
        project(at, &to->wide); \
        d = &drawn; \
        c = d->command++; \
        c->control = 0x1a01; \
        c->mode = 0x80; \
        p = &pictures[which]; \
        c->address = p->address; \
        c->size = p->size; \
        c->colour = colour_; \
        c->xa = to->x; \
        c->ya = -to->y; \
        c->xb = to->wide; \
        c->yb = to->high; \
        d->last = ((long)c - 0x25c00000) >> 3; \
        d->commands++; \
        { \
            Drawn *e = d; \
            Entry *n = e->next; \
 \
            n->depth = at[2] >> 4; \
            n->first = e->last; \
            n->last = e->last; \
            e->next++; \
            e->count++; \
        } \
    }
