/* 06031A26: surfaces, their edges, and lines, of one colour, of colours for the corners, and clear ones, which let what's
   behind them through. */

#include "drawing.h"

typedef struct { short at[4]; } Line;
typedef struct { short at[8]; } Shape;

#pragma inline(add_entry)
static void add_entry(Drawn *d, long depth)
{
    Entry *n = d->next;

    n->depth = depth >> 4;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

void draw_surface(Shape *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Shape *q;

    c->control = 0x1004;
    c->mode = 192;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_edge(Shape *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Shape *q;

    c->control = 0x1005;
    c->mode = 192;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_line(Line *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Line *q;

    c->control = 0x1006;
    c->mode = 192;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_shaded_surface(Shape *p, long depth, short colour, Shades *shades)
{
    Drawn *d = &drawn;
    Shades *g = --d->shades;
    Command *c;
    Shape *q;

    *g = *shades;
    c = d->command++;
    c->control = 0x1004;
    c->mode = 196;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    c->colour = colour;
    c->shading = (long)g >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_shaded_edge(Shape *p, long depth, short colour, Shades *shades)
{
    Drawn *d = &drawn;
    Shades *g = --d->shades;
    Command *c;
    Shape *q;

    *g = *shades;
    c = d->command++;
    c->control = 0x1005;
    c->mode = 196;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    c->colour = colour;
    c->shading = (long)g >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_shaded_line(Line *p, long depth, short colour, Shades *shades)
{
    Drawn *d = &drawn;
    Shades *g = d->shades - 1;
    Command *c;
    Line *q;

    d->shades = g;
    *g = *shades;
    c = d->command++;
    c->control = 0x1006;
    c->mode = 196;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->colour = colour;
    c->shading = (long)g >> 3;
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_clear_surface(Shape *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Shape *q;

    c->control = 0x1004;
    c->mode = 195;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_clear_edge(Shape *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Shape *q;

    c->control = 0x1005;
    c->mode = 195;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    c->xc = q->at[4];
    c->yc = -q->at[5];
    c->xd = q->at[6];
    c->yd = -q->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}

void draw_clear_line(Line *p, long depth, short colour)
{
    Drawn *d = &drawn;
    Command *c = d->command++;
    Line *q;

    c->control = 0x1006;
    c->mode = 195;
    c->colour = colour;
    q = p;
    c->xa = p->at[0];
    c->ya = -q->at[1];
    c->xb = q->at[2];
    c->yb = -q->at[3];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, depth);
}
