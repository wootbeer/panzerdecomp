/* 060AAC88: the flyer with the doors: what it does, what can be hit on it, and its parts one after the other */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Flight;
typedef struct { long at[3], size; } Round;
typedef struct { long unknown_00[6], depth, width; void *shape; long unknown_24[2]; } Model;
typedef struct { Body *body[1]; } HungPart;
struct Hull;
typedef struct {
    long at[3];
    short angle[3], when;       /* 0C */
    void (*go)(struct Hull *t), (*closed)(struct Hull *t), (*open)(struct Hull *t);     /* 14 */
    long sends_five;
} Coming;
typedef struct Hull {
    TASK
    Task *parent;
    Coming *from;                       /* 14 */
    long unknown_18[8];
    Flight flight;                      /* 38 */
    long unknown_6c;
    short turns[4];                     /* 70 */
    HungPart parts[7];                  /* 78 */
    long middle[3], end_a[3], end_b[3];         /* 94 */
    long aims[7][3];                    /* B8 */
    short flags[7];                     /* 10C */
    short unknown_11a;
    long age;                           /* 11C */
    short now;                          /* 120 */
    short life;
    char has_opened, is_open, open;     /* 124 */
    long falls;                         /* 128 */
} Hull;
extern Round ram_060C28A0[];
extern long ram_060C2910[], ram_060C291C[];
extern short ram_060C2928[];
extern long ram_0607FD10[];
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void share_06023408(void *shape, long shade);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void transform_0601F2BC(long *v, long *to, Matrix *m);
#define DRAW(model) if (is_in_view(((Model *)model)->width, ((Model *)model)->depth)) share_06023408(((Model *)model)->shape, shade_0609C96A(*(long *)((char *)top_matrix + 44)));
#define HIT(t, how, power, v) { \
    Body *b = t; \
\
    b->place.c = how; \
    b->place.d = power; \
    if (v) { \
        long *from = v; \
\
        b->place.at[0] = from[0]; \
        b->place.at[1] = from[1]; \
        b->place.at[2] = from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } }

typedef struct { TASK Task *parent; void *shape; long unknown_18, at[3], speed[3]; } Thrown;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Smoke;
typedef struct { TASK Task *parent; long at[3]; } Puff;
typedef struct { TASK Task *parent; char unknown_14[84]; long at[3]; } Flash;
void step_0601B890(Thrown *t);
void step_0601D070(Flash *t);
void step_0609BE30(Smoke *t);
void step_0609C00E(Puff *t);
void step_0609C3D6(Puff *t);
void add_five_060AC29C(Hull *t);
void draw_060AB5B0(Hull *t);
void draw_0609CA46(void *shape, void *move, int now, void *parts, void *places);
extern short first_sound;
#define THROW(time, y, z) { \
    Thrown *p = (Thrown *)add_task(t, step_0601B890); \
\
    p->at[0] = f->at[0]; \
    p->at[1] = f->at[1]; \
    p->at[2] = f->at[2]; \
    p->speed[0] = (ram_0607FB70[0] - f->at[0]) / time; \
    p->speed[1] = y; \
    p->speed[2] = z; \
    p->shape = (void *)0x2a519c; \
}
#define STOP(n) if (1) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

/* it comes, throws three at once, is shot down and falls into the sea */
void step_060AAC88(Hull *t)
{
    Flight *f = &t->flight;
    Coming *from = t->from;
    int i;

    switch (t->step) {
    case 0:
        ram_06082940[0].shown++;
        PLAY(16, 127)
        f->at[0] = from->at[0];
        f->at[1] = from->at[1];
        f->at[2] = from->at[2];
        t->turns[1] = from->angle[1];
        new_bodies(7, t->parts);
        t->parts[0].body[0]->place.group = 2;
        add_child((void *)0, t->parts[0].body[0]);
        for (i = 1; i < 7; i++) add_child(t->parts[0].body[0], t->parts[i].body[0]);
        t->life = 120;
        THROW(40, -3264, 1280)
        THROW(50, -3264, 1254)
        THROW(32, -3328, 1280)
        if (from->sends_five == 1) add_five_060AC29C(t);
        t->step++;
    case 1:
        if (ram_0607CF48.number == from->when) t->step = 4;
        from->go(t);
        if (t->parts[0].body[0]->is_hit) {
            long *hit;

            for (i = 1; i < 7; i++) {
                if (t->parts[i].body[0]->is_hit) {
                    hit = t->parts[i].body[0]->touched;
                    break;
                }
            }
            switch (t->parts[i].body[0]->hit.c) {
            case 0:
                t->life -= 3;
                break;
            case 6:
                t->life -= 12;
                break;
            }
            if (t->life > 0) {
                Flash *p = (Flash *)add_task(t, step_0601D070);

                p->at[0] = hit[0];
                p->at[1] = hit[1];
                p->at[2] = hit[2];
                PLAY(18, 127)
            } else {
                t->step = 2;
            }
        }
        if (t->has_opened) from->open(t);
        else from->closed(t);
        draw_060AB5B0(t);
        show_on_radar(f->at, 375);
        if (++t->now >= 30) t->now = 0;
        break;
    case 2: {
        Smoke *p;

        for (i = 0; i < 7; i++) t->flags[i] |= 2;
        ram_06082940[0].gone++;
        p = (Smoke *)add_task(t, step_0609BE30);
        p->at[0] = f->at[0];
        p->at[1] = f->at[1];
        p->at[2] = f->at[2];
        p->speed[0] = f->speed[0];
        p->speed[1] = f->speed[1];
        p->speed[2] = f->speed[2];
        PLAY(19, 127)
        f->pull[0] = 0;
        f->pull[1] = -6;
        f->pull[2] = 0;
        t->age = 0;
        t->now = 0;
        t->falls = 1;
        t->step++;
    }
    case 3:
        if (f->at[1] < 0) {
            Puff *p = (Puff *)add_task(t, step_0609C3D6);

            p->at[0] = f->at[0];
            p->at[1] = 0;
            p->at[2] = f->at[2];
            PLAY(20, 127)
            t->step = 4;
        }
        f->speed[0] += f->pull[0];
        f->speed[1] += f->pull[1];
        f->speed[2] += f->pull[2];
        f->at[0] += f->speed[0];
        f->at[1] += f->speed[1];
        f->at[2] += f->speed[2];
        if (++t->age >= 6) {
            Puff *p = (Puff *)add_task(t, step_0609C00E);

            p->at[0] = f->at[0];
            p->at[1] = f->at[1];
            p->at[2] = f->at[2];
            t->age = 0;
        }
        push_matrix();
        translate_top(f->at);
        rotate_top_y(t->turns[1]);
        draw_0609CA46((void *)0x2a0858, (void *)0x2a4fec, t->now, 0, 0);
        pop_matrix();
        if (t->now < 79) t->now++;
        break;
    case 4:
        STOP(16)
        free_bodies_of(7, t->parts);
        t->routine = 0;
        break;
    }
}

void draw_060AB5B0(Hull *t)
{
    Flight *f = &t->flight;
    long seen[3], by[3];
    Matrix *m;
    int i;

    by[0] = f->speed[0] - ram_0607FB7C[0];
    by[1] = f->speed[1] - ram_0607FB7C[1];
    by[2] = f->speed[2] - ram_0607FB7C[2];
    push_matrix();
    translate_top(f->at);
    rotate_top_y(t->turns[1]);
    DRAW(0x2a0858)
    m = top_matrix;
    transform_0601F2BC(ram_060C28A0[0].at, seen, m);
    add_to_layer(t->parts[0].body[0], seen);
    HIT(t->parts[0].body[0], 6, 30, by)
    t->parts[0].body[0]->is_hit = 0;
    t->parts[0].body[0]->tests = 1;
    set_sphere(t->parts[0].body[0], seen, ram_060C28A0->size);
    for (i = 1; i < 7; i++) {
        transform_0601F2BC(ram_060C28A0[i].at, seen, m);
        HIT(t->parts[i].body[0], 6, 30, by)
        if (1) {
            t->parts[i].body[0]->is_hit = 0;
            t->parts[i].body[0]->tests = 1;
        }
        set_sphere(t->parts[i].body[0], seen, ram_060C28A0[i].size);
        transform_0601F224(seen, t->aims[i], ram_0607FD10);
    }
    transform_0601F2BC(ram_060C28A0[2].at, seen, m);
    add_target(t, t->aims[2], &t->flags[2], 0, seen);
    transform_0601F2BC(ram_060C28A0[5].at, seen, m);
    add_target(t, t->aims[5], &t->flags[5], 0, seen);
    push_matrix();
    translate_top_x(-2000);
    translate_top_y(6763);
    translate_top_z(((short *)0x2a0ec4)[t->now]);
    rotate_top_z(0x82);
    DRAW(0x2a0884)
    pop_matrix();
    push_matrix();
    translate_top_x(-1398);
    translate_top_y(7895);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0f00)[t->now]);
    DRAW(0x2a08b0)
    pop_matrix();
    push_matrix();
    translate_top_x(2000);
    translate_top_y(6763);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0fb4)[t->now]);
    DRAW(0x2a08dc)
    pop_matrix();
    push_matrix();
    translate_top_x(1398);
    translate_top_y(7895);
    translate_top_z(241);
    rotate_top_z(((short *)0x2a0ff0)[t->now]);
    DRAW(0x2a0908)
    pop_matrix();
    push_matrix();
    translate_top_y(-1179);
    translate_top_z(321);
    transform_0601F2BC(ram_060C291C, seen, top_matrix);
    transform_0601F224(seen, t->end_b, ram_0607FD10);
    DRAW(0x2a0934)
    push_matrix();
    translate_top_y(1179);
    translate_top_z(-321);
    transform_0601F2BC(ram_060C2910, seen, top_matrix);
    transform_0601F224(seen, t->end_a, ram_0607FD10);
    DRAW(0x2a0960)
    pop_matrix();
    push_matrix();
    translate_top_y(1179);
    translate_top_z(-321);
    DRAW(0x2a098c)
    pop_matrix();
    pop_matrix();
    {
        Matrix *m = top_matrix;

        seen[0] = (*m)[9];
        seen[1] = (*m)[10];
        seen[2] = (*m)[11];
    }
    transform_0601F224(seen, t->middle, ram_0607FD10);
    DRAW(0x2a09b8)
    push_matrix();
    translate_top_y(-2119);
    translate_top_z(-400);
    DRAW(0x2a09e4)
    pop_matrix();
    push_matrix();
    translate_top_y(-2119);
    translate_top_z(-400);
    if (t->is_open) rotate_top_z((ram_060C2928 + t->open)[15]);
    DRAW(0x2a0a10)
    pop_matrix();
    push_matrix();
    translate_top_x(-4154);
    translate_top_y(3141);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a0f3c)[t->now]);
    DRAW(0x2a0a3c)
    pop_matrix();
    push_matrix();
    translate_top_x(-2885);
    translate_top_y(4758);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a0f78)[t->now]);
    DRAW(0x2a0a68)
    pop_matrix();
    push_matrix();
    translate_top_x(2885);
    translate_top_y(4758);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a102c)[t->now]);
    DRAW(0x2a0a94)
    pop_matrix();
    push_matrix();
    translate_top_x(4154);
    translate_top_y(3141);
    translate_top_z(-3157);
    rotate_top_y(((short *)0x2a1068)[t->now]);
    DRAW(0x2a0ac0)
    pop_matrix();
    pop_matrix();
}
