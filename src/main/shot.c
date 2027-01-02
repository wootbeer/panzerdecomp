/* 0601B890: the enemies' shots. One flies straight on or towards the dragon; it's over after 200 pictures, or when it hits. */
#include "collide.h"
#include "task.h"

typedef struct { char c[10]; } Ten;         /* a picture */
typedef struct { long at[3], step[3]; } Flight;

typedef struct {                /* a moving picture */
    Ten *pictures;
    unsigned short *modes, *colours;
    unsigned long count;
} Film;

typedef struct Shot Shot;

typedef struct {                /* what sort of shot; a routine of its own can take the place of each part */
    long flags;                 /* 2: a ball, not a line; 4: starts towards the dragon; 8: turns to it; 16: the ground doesn't stop it */
    void (*start)(Shot *);
    int (*is_over)(Shot *);
    TaskRoutine *after;         /* 0C: what comes of it, */
    Film **films;               /* and with which pictures */
    void (*move)(Shot *);       /* 14 */
    void (*draw)(Shot *);       /* 18 */
    Film *first, *then;         /* 1C: then again and again */
    long how, power, radius;    /* 24 */
} Kind;

struct Shot {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Kind *kind;                 /* 14 */
    long which;                 /* 18: of what can come of it */
    Flight flight;              /* 1C */
    char unknown_34[32];
    long before[3];             /* 54: where it was in the last picture */
    char unknown_60[4];
    long speed;                 /* 64 */
    long age;                   /* 68 */
    Body body;                  /* 6C */
    long aims_from, aims_to;    /* EC: the ages between which it turns to the dragon */
    long film;                  /* F4: 0: the first, 1: the one after it */
    long now;                   /* F8: the picture */
};

typedef struct {                /* what's left of it, as step_0601BCC8 has it */
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Film *film;                 /* 14 */
    long unknown_18;
    Flight flight;              /* 1C */
    char unknown_34[196];
    long now;                   /* F8 */
} Remains;

typedef long Matrix[12];
extern Matrix *top_matrix;
typedef struct { char unknown_00[48]; long speed[3]; } Ground;
extern Ground ram_0607CF48;
extern long ram_0607FB70[3], ram_0607FB7C[3];       /* the dragon's place, and what it moves by */
extern Ten ram_00233D30[3], ram_00233D6C[2], ram_00233D98[8], ram_00233E18[8], ram_00233E98[8];

long fixed_mul(long a, long b);
long fixed_div(long a, long b);
long square_root(long x);
void transform_0601F2BC(long *v, long *to, Matrix *m);
Task *add_task(void *parent, void *routine);
void step_0601BCC8(Remains *t);
int is_over_0601BC86(Shot *t);
char aim_0601BF1C(long *from, long speed, long *to);
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void draw_0601D788(Ten *s, int control, int mode, int colour, void *shades);
void draw_0601D34A(long *place, Ten *s, int control, int mode, int colour, void *shades);
void draw_0601D938(long *from, long *to, Ten *s, int control, int mode, int colour, void *shades);

#define COPY(to, from) { \
    (to)[0] = (from)[0]; \
    (to)[1] = (from)[1]; \
    (to)[2] = (from)[2]; }

#define ADD(to, v) { \
    (to)[0] += (v)[0]; \
    (to)[1] += (v)[1]; \
    (to)[2] += (v)[2]; }

/* a - b */
#define FROM(to, a, b) { \
    (to)[0] = (a)[0] - (b)[0]; \
    (to)[1] = (a)[1] - (b)[1]; \
    (to)[2] = (a)[2] - (b)[2]; }

#define LENGTH(v) square_root(fixed_mul((v)[0], (v)[0]) + fixed_mul((v)[1], (v)[1]) + fixed_mul((v)[2], (v)[2]))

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

/* a picture is ten bytes, and its number a char */
#define PICTURE(table, n) (&(table)[(char)(n)])

/* 0601B890: a shot of any kind */
void step_0601B890(Shot *t)
{
    Kind *k = t->kind;
    Flight *f = &t->flight;
    unsigned short colour, mode;
    Vector v;
    Matrix *m = top_matrix;
    Ten *picture;
    int over;
    Vector seen[2];

    switch (t->step) {
    case 0:
        if (k->start) k->start(t);
        else {
            if (k->flags & 2) {
                t->body.place.group = 2;
                add_child(0, &t->body);
            } else {
                t->body.place.group = 4;
                add_child(0, &t->body);
            }
            if (k->flags & 4) aim_0601BF1C(f->at, t->speed, f->step);
            if (k->first == 0) t->film++;
        }
        t->step++;
    case 1:
        if (k->move) k->move(t);
        else {
            if (k->flags & 8) {
                if (t->age >= t->aims_from && t->age <= t->aims_to) aim_0601BF1C(f->at, t->speed, f->step);
            }
            COPY(t->before, f->at)
            ADD(f->at, f->step)
        }
        if (k->is_over) over = k->is_over(t);
        else over = is_over_0601BC86(t);
        switch (over) {
        case 0:
            FROM(v, f->step, ram_0607FB7C)
            if (k->draw) k->draw(t);
            else {
                switch (t->film) {
                case 0:
                    picture = &k->first->pictures[t->now];
                    mode = k->first->modes[t->now];
                    colour = k->first->colours[t->now];
                    if (++t->now >= k->first->count) t->film++;
                    break;
                case 1:
                    picture = &k->then->pictures[t->now];
                    mode = k->then->modes[t->now];
                    colour = k->then->colours[t->now];
                    if (++t->now >= k->then->count) t->now = 0;
                    break;
                }
                if (k->flags & 2) {
                    transform_0601F2BC(f->at, seen[0], m);
                    add_to_layer(&t->body, seen[0]);
                    CAN_HIT(t, v, k->how, k->power)
                    set_sphere(&t->body, seen[0], k->radius);
                    draw_0601D34A(seen[0], picture, 4096, mode, colour, 0);
                } else {
                    if (1) { FROM(v, f->step, ram_0607FB7C) }
                    m = top_matrix;
                    transform_0601F2BC(t->before, seen[0], m);
                    transform_0601F2BC(f->at, seen[0] + 3, m);
                    add_to_layer(&t->body, seen[0] + 3);
                    CAN_HIT(t, v, k->how, k->power)
                    set_line(&t->body, seen[0], seen[0] + 3);
                    draw_0601D938(seen[0], seen[0] + 3, picture, 4096, mode, colour, 0);
                }
            }
            break;
        case 1:
            t->routine = 0;
            break;
        case 2:
            if (k->after) {
                t->step = 0;
                t->routine = k->after[t->which];
            } else {
                t->step = 0;
                t->routine = (TaskRoutine)step_0601BCC8;
                t->kind = (Kind *)0x233ff8;
            }
            break;
        case 3:
            if (k->after) {
                Remains *r = (Remains *)add_task(t, k->after[t->which]);

                r->film = k->films[t->which];
            }
            break;
        }
        t->age++;
        break;
    }
}

/* 1: it's over; 2: it was hit by the dragon's shots, and something comes of it */
int is_over_0601BC86(Shot *t)
{
    if (t->age > 200) return 1;
    if (t->body.is_hit != 0) {
        if (t->body.hit.group == 1) return 2;
        return 1;
    }
    if (t->flight.at[1] <= 0 && !(t->kind->flags & 16)) return 1;
    return 0;
}

/* 0601BCC8: what's left of it: a moving picture that goes by with the ground */
void step_0601BCC8(Remains *t)
{
    Film *film = t->film;

    switch (t->step) {
    case 0:
        t->now = 0;
        t->step++;
    case 1:
        ADD(t->flight.at, ram_0607CF48.speed)
        push_matrix();
        translate_top(t->flight.at);
        draw_0601D788(&film->pictures[t->now], 4096, film->modes[t->now], film->colours[t->now], 0);
        pop_matrix();
        if (++t->now >= film->count) t->routine = 0;
        break;
    }
}

/* 0601BD8C: how something must go with this speed to meet what the dragon's way takes it to. 0: it can't */
char aim_0601BD8C(long *from, long speed, long *to)
{
    long d[3], squares[3], goal[3];
    long a, b, c, n, time;

    FROM(d, from, ram_0607FB70)
    squares[0] = fixed_mul(d[0], d[0]);
    squares[1] = fixed_mul(d[1], d[1]);
    squares[2] = fixed_mul(d[2], d[2]);
    a = fixed_mul(ram_0607FB7C[2], ram_0607FB7C[2]);
    c = fixed_mul(speed, speed);
    n = fixed_mul(squares[2], a) - fixed_mul(a - c, squares[0] + squares[1] + squares[2]);
    if (n < 0) return 0;
    b = fixed_mul(d[2], ram_0607FB7C[2]);
    time = fixed_div(b - square_root(n), a - c);
    if (time <= 0) return 0;
    time = (time & 0xffff0000) + 0x10000;           /* whole pictures */
    goal[0] = ram_0607FB70[0];
    goal[1] = ram_0607FB70[1];
    goal[2] = ram_0607FB70[2] + fixed_mul(time, ram_0607FB7C[2]);
    to[0] = fixed_div(goal[0] - from[0], time);
    to[1] = fixed_div(goal[1] - from[1], time);
    to[2] = fixed_div(goal[2] - from[2], time);
    return 1;
}

/* 0601BF1C: how something must go to reach the dragon with this speed, and with what goes by. 0: it's there */
char aim_0601BF1C(long *from, long speed, long *to)
{
    long d[3];
    long far, time;

    FROM(d, ram_0607FB70, from)
    far = LENGTH(d);
    time = fixed_div(far, speed) + 0xffff & 0xffff0000;
    if (time == 0) return 0;
    to[0] = fixed_div(d[0], time) + ram_0607CF48.speed[0];
    to[1] = fixed_div(d[1], time) + ram_0607CF48.speed[1];
    to[2] = fixed_div(d[2], time) + ram_0607CF48.speed[2];
    return 1;
}

/* a line of light, two pictures; whoever starts it gives its way */
void step_0601BFFC(Shot *t)
{
    Vector seen[2], v;
    Flight *f = &t->flight;
    Matrix *m;

    switch (t->step) {
    case 0:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        COPY(t->before, f->at)
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        m = top_matrix;
        transform_0601F2BC(t->before, seen[0], m);
        transform_0601F2BC(f->at, seen[0] + 3, m);
        add_to_layer(&t->body, seen[0]);
        CAN_HIT(t, v, 1, 7)
        set_line(&t->body, seen[0], seen[0] + 3);
        draw_0601D938(seen[0], seen[0] + 3, PICTURE(ram_00233D6C, t->age & 1), 4096, 128, 1600, 0);
        t->age++;
        break;
    }
}

/* the same, towards the dragon */
void step_0601C184(Shot *t)
{
    Vector seen[2], v;
    Flight *f = &t->flight;
    Matrix *m;

    switch (t->step) {
    case 0:
        aim_0601BF1C(f->at, t->speed, f->step);
        t->step++;
    case 1:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        COPY(t->before, f->at)
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        m = top_matrix;
        transform_0601F2BC(t->before, seen[0], m);
        transform_0601F2BC(f->at, seen[0] + 3, m);
        add_to_layer(&t->body, seen[0]);
        CAN_HIT(t, v, 1, 7)
        set_line(&t->body, seen[0], seen[0] + 3);
        draw_0601D938(seen[0], seen[0] + 3, PICTURE(ram_00233D6C, t->age & 1), 4096, 128, 1600, 0);
        t->age++;
        break;
    }
}

/* a ball, towards the dragon; it can be shot down */
void step_0601C352(Shot *t)
{
    Vector seen, v;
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

                r->film = (Film *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, v, 1, 17)
        set_sphere(&t->body, seen, 512);
        if (t->now < 3) draw_0601D34A(seen, PICTURE(ram_00233D30, t->now), 4096, 128, 1568, 0);
        else draw_0601D34A(seen, PICTURE(ram_00233D98, t->now - 3), 4096, 128, 1728, 0);
        t->age++;
        if (++t->now >= 11) t->now = 3;
    }
}

/* the same, but it turns to the dragon on the way */
void step_0601C568(Shot *t)
{
    Vector seen, v;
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

                r->film = (Film *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        if (t->age >= t->aims_from && t->age <= t->aims_to) aim_0601BF1C(f->at, t->speed, f->step);
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, v, 1, 17)
        set_sphere(&t->body, seen, 512);
        if (t->now < 3) draw_0601D34A(seen, PICTURE(ram_00233D30, t->now), 4096, 128, 1568, 0);
        else draw_0601D34A(seen, PICTURE(ram_00233D98, t->now - 3), 4096, 128, 1728, 0);
        if (++t->now >= 11) t->now = 3;
        t->age++;
        break;
    }
}

/* a line of eight pictures */
void step_0601C79C(Shot *t)
{
    Vector seen[2], v;
    Flight *f = &t->flight;
    Matrix *m;

    switch (t->step) {
    case 0:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 1:
        if (t->age > 200) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        COPY(t->before, f->at)
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        m = top_matrix;
        transform_0601F2BC(t->before, seen[0], m);
        transform_0601F2BC(f->at, seen[0] + 3, m);
        add_to_layer(&t->body, seen[0]);
        CAN_HIT(t, v, 2, 7)
        set_line(&t->body, seen[0], seen[0] + 3);
        draw_0601D938(seen[0], seen[0] + 3, PICTURE(ram_00233E18, t->age & 7), 4096, 128, 1696, 0);
        t->age++;
        break;
    }
}

/* the same, towards the dragon */
void step_0601C944(Shot *t)
{
    Vector seen[2], v;
    Flight *f = &t->flight;
    Matrix *m;

    switch (t->step) {
    case 0:
        aim_0601BF1C(f->at, t->speed, f->step);
        t->step++;
    case 1:
        t->body.place.group = 4;
        add_child(0, &t->body);
        t->step++;
    case 2:
        if (t->age > 200) {
            t->routine = 0;
            return;
        }
        if (t->body.is_hit != 0) {
            t->routine = 0;
            return;
        }
        COPY(t->before, f->at)
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        m = top_matrix;
        transform_0601F2BC(t->before, seen[0], m);
        transform_0601F2BC(f->at, seen[0] + 3, m);
        add_to_layer(&t->body, seen[0]);
        CAN_HIT(t, v, 2, 7)
        set_line(&t->body, seen[0], seen[0] + 3);
        draw_0601D938(seen[0], seen[0] + 3, PICTURE(ram_00233E18, t->age & 7), 4096, 128, 1696, 0);
        t->age++;
        break;
    }
}

/* another ball */
void step_0601CAFC(Shot *t)
{
    Vector seen, v;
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

                r->film = (Film *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, v, 2, 17)
        set_sphere(&t->body, seen, 512);
        if (t->now < 3) draw_0601D34A(seen, PICTURE(ram_00233D30, t->now), 4096, 128, 1568, 0);
        else draw_0601D34A(seen, PICTURE(ram_00233E98, t->now - 3), 4096, 128, 1648, 0);
        if (++t->now >= 11) t->now = 3;
        t->age++;
        break;
    }
}

/* the same, but it turns to the dragon on the way */
void step_0601CD10(Shot *t)
{
    Vector seen, v;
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

                r->film = (Film *)0x233ff8;
                COPY(r->flight.at, f->at)
                COPY(r->flight.step, f->step)
            }
            t->routine = 0;
            return;
        }
        if (t->age >= t->aims_from && t->age <= t->aims_to) aim_0601BF1C(f->at, t->speed, t->flight.step);
        ADD(f->at, f->step)
        FROM(v, f->step, ram_0607FB7C)
        transform_0601F2BC(f->at, seen, m);
        add_to_layer(&t->body, seen);
        CAN_HIT(t, v, 2, 17)
        set_sphere(&t->body, seen, 512);
        if (t->now < 3) draw_0601D34A(seen, PICTURE(ram_00233D30, t->now), 4096, 128, 1568, 0);
        else draw_0601D34A(seen, PICTURE(ram_00233E98, t->now - 3), 4096, 128, 1648, 0);
        if (++t->now >= 11) t->now = 3;
        t->age++;
        break;
    }
}
