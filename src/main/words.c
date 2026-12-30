/* 0601EAEC: words over a movie, one after another, that come and go by a fade. */
#include "drawing.h"

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;
    short to_red, to_green, to_blue, left;
    char over;                          /* 20 */
} Fade;

typedef struct { long wait, show, picture; short x, y; } Line;       /* wait less than 0: the end */
typedef struct { long show, picture; short x, y; } ShortLine;       /* show less than 0: the end */

typedef struct Words Words;
struct Words {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, unknown_0e[2];
    Words *parent;                      /* 10 */
    Line *line;                         /* 14 */
    long time;                          /* 18 */
    short x, y;                         /* 1C */
    long picture;                       /* 20 */
};

extern Fade ram_060825BC, ram_060825E0;
extern long ram_0608235C;               /* buttons that were pressed just now */
extern char ram_06045C8C[];
extern ShortLine ram_06045C50[];

void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n);
void load_file(char *name, void *to);
int copy_later(void *from, void *to, int n);

/* the shift that a fade has come to, as a colour */
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)

#pragma inline(add_entry)
static void add_entry(Drawn *d, long depth)
{
    Entry *n = d->next;

    n->depth = depth;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

/* as long as what shows the movie is there */
void step_0601EAEC(Words *t)
{
    if (t->parent->routine == 0) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->time = t->line->wait;
        if (t->time < 0) {
            t->routine = 0;
            return;
        }
        t->step++;
    case 1:
        if (t->time-- != 0) return;
        {
            Line *l = t->line;

            t->time = l->show;
            t->picture = l->picture;
            t->x = l->x;
            t->y = l->y;
            t->line = l + 1;
        }
        fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0xc210, 60);
        t->step++;
    case 2:
        if (t->time-- == 0) {
            fade_06028050(&ram_060825E0, NOW(ram_060825E0), 0x8000, 60);
            t->step++;
        }
        break;
    case 3:
        if (!ram_060825E0.over) break;
        t->step = 0;
        break;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;
        Picture *p;

        c->control = 0x1000;
        c->mode = 128;
        c->colour = 0;
        p = &pictures[t->picture];
        c->address = p->address;
        c->size = p->size;
        c->xa = t->x;
        c->ya = -t->y;
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
    }
}

/* the words before the game; a button takes one away before its time */
void step_0601ECD0(Words *t)
{
    switch (t->step) {
    case 0:
        load_file(ram_06045C8C, (void *)0x25c2a900);
        pictures = (Picture *)0x26c66c;
        copy_later((void *)0x234188, (void *)0x25f00000, 16);
        t->line = (Line *)ram_06045C50;
        t->step++;
    case 1:
        {
            ShortLine *l = (ShortLine *)t->line;

            t->time = l->show;
            if (t->time < 0) {
                t->routine = 0;
                return;
            }
            t->picture = l->picture;
            t->x = l->x;
            t->y = l->y;
            t->line = (Line *)(l + 1);
        }
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        t->step++;
    case 2:
        if (!ram_060825BC.over) break;
        t->step++;
    case 3:
        if (!(ram_0608235C & 6) && t->time-- != 0) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0x8000, 60);
        t->step++;
    case 4:
        if (!ram_060825BC.over) break;
        t->step = 1;
        return;
    }
    {
        Drawn *d = &drawn;
        Command *c = d->command++;
        Picture *p;

        c->control = 0x1000;
        c->mode = 128;
        c->colour = 0;
        p = &pictures[t->picture];
        c->address = p->address;
        c->size = p->size;
        c->xa = t->x;
        c->ya = -t->y;
        d->last = ((long)c - COMMANDS) >> 3;
        d->commands++;
        add_entry(d, 0);
    }
}
