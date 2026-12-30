/* 0601BD8C: the enemies' shots. One flies straight on or towards the dragon; it's over after 200 pictures, or when it hits. */
#include "collide.h"
#include "task.h"

typedef struct { char c[10]; } Ten;         /* a picture */
typedef struct { long at[3], step[3]; } Flight;

typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    long unknown_14, unknown_18;
    Flight flight;              /* 1C */
    char unknown_34[32];
    long before[3];             /* 54: where it was in the last picture */
    char unknown_60[4];
    long speed;                 /* 64 */
    long age;                   /* 68 */
    Body body;                  /* 6C */
    long aims_from, aims_to;    /* EC: the ages between which it turns to the dragon */
    long unknown_f4;
    long now;                   /* F8: the picture */
} Shot;

typedef struct {                /* what's left of it, as step_0601BCC8 has it */
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    void *film;                 /* 14 */
    long unknown_18;
    Flight flight;              /* 1C */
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
void step_0601BCC8();
void draw_0601D34A(long *place, Ten *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);
void draw_0601D938(long *from, long *to, Ten *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);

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

                r->film = (void *)0x233ff8;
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

                r->film = (void *)0x233ff8;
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

                r->film = (void *)0x233ff8;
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

                r->film = (void *)0x233ff8;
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
