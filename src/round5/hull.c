/* 060AB5B0: the flyer with the doors, as it flies: what can be hit on it, and its parts one after the other */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { long at[3], size; } Round;
typedef struct { long unknown_00[6], depth, width; void *shape; long unknown_24[2]; } Model;
typedef struct { Body *body[1]; } HungPart;
typedef struct {
    TASK
    long unknown_10[10];
    Flight flight;                      /* 38 */
    char unknown_50[32];
    short turns[4];                     /* 70 */
    HungPart parts[7];                  /* 78 */
    long middle[3], end_a[3], end_b[3];         /* 94 */
    long aims[7][3];                    /* B8 */
    short flags[7];                     /* 10C */
    char unknown_11a[6];
    short now;                          /* 120 */
    char unknown_122[3], is_open, open; /* 125 */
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
    long *from = v; \
    b->place.c = how; \
    b->place.d = power; \
    if (v) { \
        b->place.at[0] = from[0]; \
        b->place.at[1] = from[1]; \
        b->place.at[2] = from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } }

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
    i = 1;
    do {
        transform_0601F2BC(ram_060C28A0[i].at, seen, m);
        HIT(t->parts[i].body[0], 6, 30, by)
        t->parts[i].body[0]->is_hit = 0;
        t->parts[i].body[0]->tests = 1;
        set_sphere(t->parts[i].body[0], seen, (ram_060C28A0 + i)->size);
        transform_0601F224(seen, (long *)((char *)t->aims + (char)((char)i * 12)), ram_0607FD10);
    } while (++i < 7);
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
