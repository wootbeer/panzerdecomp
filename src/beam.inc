/* how a beam is drawn: shared by the episodes that have one, each with its own picture. DRAW_BEAM: the name of the routine */
#define SINES ((long *)0x200000)
#define COSINES ((long *)0x201000)
int clip_06026BBC(Ends *from, Ends *to);
int project(long *v, Pixel *to);
short arctangent(long y, long x);
long fixed_mul(long a, long b);

/* as draw_0601D938, with what is behind the eye cut off */
void DRAW_BEAM(Ends *ends, long size, long unused)
{
    Ends seen;
    long wide[3];
    struct { Pixel a, b, c, d; } corner;
    Pixel half[2];
    short across[2], up[2];
    short angle;
    Drawn *d;
    Command *c;

    if (!clip_06026BBC(ends, &seen)) return;
    project(seen.from, &corner.a);
    project(seen.to, &corner.d);
    corner.b.x = corner.a.x;
    corner.b.y = corner.a.y;
    corner.c.x = corner.d.x;
    corner.c.y = corner.d.y;
    wide[0] = size;
    wide[1] = size;
    wide[2] = seen.from[2];
    project(wide, &half[0]);
    wide[2] = seen.to[2];
    project(wide, &half[1]);
    if (corner.d.y - corner.a.y == 0 && corner.d.x - corner.a.x == 0) {
        across[0] = 0;
        up[0] = half[0].x / 2;
        across[1] = 0;
        up[1] = half[1].x / 2;
    } else {
        angle = arctangent(corner.d.y - corner.a.y, corner.d.x - corner.a.x);
        across[0] = fixed_mul(half[0].x / 2, SINES[angle & 4095]);
        up[0] = fixed_mul(half[0].x / 2, COSINES[angle & 4095]);
        across[1] = fixed_mul(half[1].x / 2, SINES[angle & 4095]);
        up[1] = fixed_mul(half[1].x / 2, COSINES[angle & 4095]);
    }
    corner.a.x += across[0] - up[0];
    corner.a.y += -up[0] - across[0];
    corner.b.x += -across[0] - up[0];
    corner.b.y += up[0] - across[0];
    corner.c.x += -across[1] + up[1];
    corner.c.y += up[1] + across[1];
    corner.d.x += across[1] + up[1];
    corner.d.y += -up[1] + across[1];
    d = &drawn;
    c = d->command++;
    c->control = 0x1002;
    c->mode = 200;
    c->colour = BEAM_COLOUR;
    {
        Picture *p = &pictures[BEAM_PICTURE];
        c->address = p->address;
        c->size = p->size;
    }
    c->xa = corner.a.x;
    c->ya = -corner.a.y;
    c->xb = corner.b.x;
    c->yb = -corner.b.y;
    c->xc = corner.c.x;
    c->yc = -corner.c.y;
    c->xd = corner.d.x;
    c->yd = -corner.d.y;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    {
        Drawn *e = &drawn;
        Entry *n = e->next;
        n->depth = seen.to[2] >> 4;
        n->first = e->last;
        n->last = e->last;
        e->next++;
        e->count++;
    }
}
