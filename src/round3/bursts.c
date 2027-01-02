/* 0609CE48: two sprays, pictures that stand where something was hit and go through their shapes one by one, and a burst of fourteen that flies on */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
typedef struct { TASK Task *parent; long at[3]; short now; } Puff;
typedef struct { TASK Task *parent; long unknown_14, at[3]; unsigned long now; } Flash;
void draw_0601D4E8(Shape *s, unsigned short size, unsigned short mode, unsigned short colour, void *shades);
extern char ram_060BBC24[], ram_060BBCB0[], ram_060BBCE2[], ram_060BBD8A[];
extern short ram_060BBD5A[], ram_060BBD72[];

typedef struct { long *x, *y, *z; } Path;
typedef struct { Path path; long unknown_0c[3]; } Long;
typedef struct { Path path; long unknown_0c; } Short;
typedef struct { TASK Task *parent; long at[3], unknown_20[11]; signed char now[8]; short age; } Eight;
typedef struct { TASK Task *parent; long at[3], unknown_20[21]; signed char now[4], wait, unknown_79; short age, colour; signed char is_near; } Nine;
extern Long ram_060B9ED8[8];
extern Shape ram_060B9F98[16], ram_060BA038[21];
extern unsigned short ram_060BA10A[], ram_060BBB88[6];
extern Shape *ram_060BBB78[4];
extern Short ram_060BBB94[];
int is_in_view(long width, long depth);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);

/* eight that fly out, two kinds in turn */
#define ONE_OF_EIGHT(table, count) \
    { \
        unsigned short colour; \
 \
        push_matrix(); \
        translate_top_x(ram_060B9ED8[i].path.x[t->age]); \
        translate_top_y(ram_060B9ED8[i].path.y[t->age]); \
        translate_top_z(-ram_060B9ED8[i].path.z[t->age]); \
        switch (t->now[i]) { \
        case 0: \
            colour = ram_060BA10A[0]; \
            break; \
        case 1: \
            colour = ram_060BA10A[1]; \
            break; \
        default: \
            colour = ram_060BA10A[2]; \
            break; \
        } \
        if (t->now[i] >= 0) draw_0601D4E8(&table[t->now[i]], 4096, 136, colour, 0); \
        pop_matrix(); \
        if (++t->now[i] >= count) t->now[i] = 0; \
    }
void step_0609CE48(Eight *t)
{
    int i;

    switch (t->step) {
    case 0:
        i = 0;
        do {
            t->now[i] = -i;
            i++;
        } while (i < 8);
        t->step++;
    case 1:
        push_matrix();
        translate_top(t->at);
        i = 0;
        do {
            ONE_OF_EIGHT(ram_060B9F98, 16U)
            i++;
            ONE_OF_EIGHT(ram_060BA038, 21U)
            i++;
        } while (i < 8);
        pop_matrix();
        if (++t->age >= 8) t->routine = 0;
        break;
    }
}

/* one, and if it is near eight more around it */
#define NEXT_OF(k, count) if (++t->now[k] >= count) t->now[k] = 0;
void step_0609D0F4(Nine *t)
{
    short i;

    switch (t->step) {
    case 0:
        t->wait = 2;
        t->step++;
    case 1:
        if (t->age % 6 == 0) t->colour = ram_060BBB88[t->age / 6];
        if (t->age >= 30) t->step++;
    case 2:
        if (t->age >= 59) t->routine = 0;
        push_matrix();
        translate_top(t->at);
        translate_top_x(ram_060BBB94[0].path.x[t->age]);
        translate_top_y(ram_060BBB94[0].path.y[t->age]);
        translate_top_z(ram_060BBB94[0].path.z[t->age]);
        t->is_near = (*top_matrix)[11] > 0x12c00 ? 0 : 1;
        if (is_in_view(0, -0x1400)) draw_0601D4E8(&ram_060BBB78[0][t->now[0]], 4096, 136, t->colour, 0);
        pop_matrix();
        if (t->is_near) {
            for (i = 1; i < 9; i++) {
                push_matrix();
                translate_top(t->at);
                translate_top_x(ram_060BBB94[i].path.x[t->age]);
                translate_top_y(ram_060BBB94[i].path.y[t->age]);
                translate_top_z(ram_060BBB94[i].path.z[t->age]);
                if (is_in_view(0, -0x1400)) draw_0601D4E8(&ram_060BBB78[i & 3][t->now[i & 3]], 4096, 136, t->colour, 0);
                pop_matrix();
            }
        }
        if (--t->wait <= 0) {
            NEXT_OF(0, 7U)
            NEXT_OF(1, 8U)
            NEXT_OF(2, 6U)
            NEXT_OF(3, 7U)
            t->wait = 2;
        }
        t->age++;
        break;
    }
}

void step_0609D3B6(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBC24[(unsigned char)((unsigned char)t->now * 10)], 4096, 136, 0xf26c, 0);
    pop_matrix();
    if (++t->now >= 14U) t->routine = 0;
}

void step_0609D428(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBCB0[(char)((char)t->now * 10)], 4096, 136, 0xf264, 0);
    pop_matrix();
    if (++t->now >= 5U) t->routine = 0;
}

void step_0609D49C(Puff *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBCE2[(char)((char)t->now * 10)], 4096, ram_060BBD5A[t->now], ram_060BBD72[t->now], 0);
    pop_matrix();
    if (++t->now >= 12U) t->routine = 0;
}

void step_0609D530(Flash *t)
{
    push_matrix();
    translate_top(t->at);
    draw_0601D4E8((Shape *)&ram_060BBD8A[(char)((char)t->now * 10)], 4096, 136, 0xf000, 0);
    pop_matrix();
    if (++t->now >= 9) t->routine = 0;
}

/* a burst of fourteen pictures, each on a way of its own, that flies on and can hit */
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Flight;
typedef struct {
    TASK
    Task *parent;
    long unknown_14;
    Flight flight;                      /* 18 */
    long unknown_4c;
    Body body;                          /* 50 */
    long kind, now[14];                 /* D0 */
} Blast;
extern Shape ram_060BBDE4[20];
extern short ram_060BBEAC[20], ram_060BBED4[20];
extern long ram_060BBEFC[4][14], ram_060BBFDC[20];
void draw_0601D788(Shape *s, unsigned short control, unsigned short mode, unsigned short colour, void *shades);

void step_0609D580(Blast *t)
{
    long at[3];
    int i, is_over;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        for (i = 0; i < 14; i++) t->now[i] = ram_060BBEFC[t->kind][i];
        t->step++;
    case 1:
        t->flight.speed[0] += t->flight.pull[0];
        t->flight.speed[1] += t->flight.pull[1];
        t->flight.speed[2] += t->flight.pull[2];
        t->flight.at[0] += t->flight.speed[0];
        t->flight.at[1] += t->flight.speed[1];
        t->flight.at[2] += t->flight.speed[2];
        push_matrix();
        translate_top(t->flight.at);
        if (t->now[0] >= 0 && t->now[0] < 20UL) {
            {
                Matrix *m = top_matrix;

                at[0] = (*m)[9];
                at[1] = (*m)[10];
                at[2] = (*m)[11];
            }
            add_to_layer(&t->body, at);
            HARMS(&t->body, 4, 40, (long *)0)
            t->body.is_hit = 0;
            t->body.tests = 1;
            set_sphere(&t->body, at, ram_060BBFDC[t->now[0]]);
        }
        is_over = 1;
        for (i = 0; i < 14; i++) {
            if (t->now[i] >= 0 && t->now[i] < 20UL) {
                push_matrix();
                translate_top_x(((Long *)0x29d618)[i].path.x[t->now[i]]);
                translate_top_y(((Long *)0x29d618)[i].path.y[t->now[i]]);
                translate_top_z(((Long *)0x29d618)[i].path.z[t->now[i]]);
                draw_0601D788(&ram_060BBDE4[t->now[i]], 4096, ram_060BBED4[t->now[i]], ram_060BBEAC[t->now[i]], 0);
                pop_matrix();
                is_over = 0;
            }
            t->now[i]++;
        }
        pop_matrix();
        if (is_over) t->routine = 0;
        break;
    }
}
