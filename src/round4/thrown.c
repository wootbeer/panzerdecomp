/* 06096F64: what the boss of the fourth episode throws: a ball towards the dragon, drawn larger than the usual one; it can be shot down */
#include "collide.h"
#include "task.h"
#include "drawing.h"
#define TASK_HEAD \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char is_over, step, unknown_0e[2];
typedef struct { long at[3], step[3]; } Flight;
typedef struct { short x, y; } Pixel;
typedef struct {
    TASK_HEAD
    Task *parent;
    long unknown_14[2];
    Flight flight;                      /* 1C */
    long unknown_34[12];
    long speed, age;                    /* 64 */
    Body body;                          /* 6C */
    long aims_from, aims_to, film, now; /* EC */
} Thrown;
typedef struct {
    TASK_HEAD
    Task *parent;
    void *film;                         /* 14 */
    long unknown_18;
    Flight flight;                      /* 1C */
} Remains;
typedef long Matrix[12];
extern Matrix *top_matrix;
extern long ram_0607FB7C[3];
extern long ram_060B24D8[];             /* its pictures, */
extern Pixel ram_060B2504[];            /* and how large they are */
void transform_0601F2BC(long *v, long *to, Matrix *m);
Task *add_task(void *parent, void *routine);
void step_0601BCC8(Remains *t);
char aim_0601BF1C(long *from, long speed, long *to);
int see_point(long *v, Pixel *to);
int project(long *v, Pixel *to);

#define COPY(to, v) { (to)[0] = (v)[0]; (to)[1] = (v)[1]; (to)[2] = (v)[2]; }
#define ADD(to, v) { (to)[0] += (v)[0]; (to)[1] += (v)[1]; (to)[2] += (v)[2]; }
/* a - b */
#define FROM(to, a, b) { \
    (to)[0] = (a)[0] - (b)[0]; \
    (to)[1] = (a)[1] - (b)[1]; \
    (to)[2] = (a)[2] - (b)[2]; }

/* what whoever is hit gets to know; from here on it can hit */
#define CAN_HIT(t, v, how, power) { \
    Body *b = &(t)->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (v) { \
        long *w = v; \
        b->place.at[0] = w[0]; \
        b->place.at[1] = w[1]; \
        b->place.at[2] = w[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    (t)->body.is_hit = 0; \
    (t)->body.tests = 1; }

#define IS_OFF(x, y) ((x) < -512 || (x) > 512 || (y) < -512 || (y) > 512)

#define ADD_ENTRY(d, z) { \
    Drawn *e = d; \
    Entry *n = e->next; \
\
    n->depth = (z); \
    n->first = e->last; \
    n->last = e->last; \
    e->next++; \
    e->count++; \
}
void step_06096F64(Thrown *t)
{
    Vector seen;
    Pixel corner[2];
    Vector v;
    long *u;
    Flight *f = &t->flight;
    Matrix *m = top_matrix;

    switch (t->step) {
    case 0:
        aim_0601BF1C(f->at, t->speed, f->step);
        t->step++;
    case 1:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            if (t->body.hit.group == 1) {
                Remains *r = (Remains *)add_task(t, step_0601BCC8);

                r->film = (void *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        ADD(f->at, f->step)
        u = v;
        FROM(u, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, u, 1, 25)
        set_sphere(&t->body, seen, 0x300);
        if (see_point(seen, &corner[0])) {
            Pixel *p;
            int on;

            seen[0] = ram_060B2504[t->now].x;
            seen[1] = ram_060B2504[t->now].y;
            project(seen, &corner[1]);
            on = 1;
            for (p = corner; p < corner + 2; p++) {
                Pixel *q = p;

                if (IS_OFF(q->x, q->y)) {
                    on = 0;
                    break;
                }
            }
            if (on) {
                Drawn *d = &drawn;
                Command *c = d->command++;

                c->control = 0x1a01;
                c->mode = 136;
                {
                    Picture *p = &pictures[ram_060B24D8[t->now]];

                    c->address = p->address;
                    c->size = p->size;
                }
                c->colour = 0xf214;
                {
                short *q = &corner[0].x;
                c->xa = q[0];
                c->ya = -q[1];
                c->xb = q[2];
                c->yb = q[3];
                }
                d->last = ((long)c - COMMANDS) >> 3;
                d->commands++;
                ADD_ENTRY(d, seen[2] >> 4)
            }
        }
        t->age++;
        t->age++;
        if (++t->now >= 11UL) t->now = 3;
    }
}
