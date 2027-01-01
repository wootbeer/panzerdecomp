/* 06098B10: the four bodies of a large one, its five places to aim at, and how it is drawn */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { Body *body[2]; } HungPair;
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { long at[3], size; } Round;
typedef struct {
    TASK
    Task *parent;
    long unknown_14[6];
    Flight flight;                      /* 2C */
    long unknown_44[10];
    HungPair second, first;       /* 6C */
    long place_a[3], place_b[3];        /* 7C */
    long aim_a[3], aim_b[3], unknown_ac;    /* 94 */
    short turn, unknown_b2[2], flags_a[2], flags_b[3];  /* B0 */
} Paired;
extern Round ram_060BCC9C[4];
extern long ram_060BCC84[], ram_060BCC90[], ram_060BCCDC[], ram_060BCCE8[], ram_0607FD10[];
void share_06023408(void *shape, long shade);
int is_in_view(long width, long depth);
long shade_0609C96A(long depth);
void draw_0609CA46(void *a, void *b, short angle, long c, long d);
#define DEPTH (*(long *)((char *)top_matrix + 44))
typedef struct { long at[3]; } Three;
#define TOUCHES(part) { \
    Body *b = part; \
    b->place.c = 6; \
    b->place.d = 30; \
    if (from) { \
long *v = from->at; b->place.at[0] = v[0]; b->place.at[1] = v[1]; b->place.at[2] = v[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } } \
    part->is_hit = 0; \
    part->tests = 1;

void show_06098B10(Paired *t)
{
    long at[3];
    Three by;
    Three *from = &by;
    Flight *f = &t->flight;
    long *m;

    from->at[0] = f->speed[0] - ram_0607FB7C[0];
    from->at[1] = f->speed[1] - ram_0607FB7C[1];
    from->at[2] = f->speed[2] - ram_0607FB7C[2];
    m = *top_matrix;
    transform_0601F2BC(ram_060BCC9C[0].at, at, m);
    add_to_layer(t->second.body[0], at);
    TOUCHES(t->second.body[0])
    set_sphere(t->second.body[0], at, ram_060BCC9C[0].size);
    transform_0601F2BC(ram_060BCCDC, at, m);
    transform_0601F224(at, t->aim_a, ram_0607FD10);
    add_target(t, t->aim_a, &t->flags_a[0], 0, at);
    add_target(t, t->aim_a, &t->flags_a[1], 0, at);
    transform_0601F224(ram_060BCC9C[1].at, at, m);
    TOUCHES(t->second.body[1])
    set_sphere(t->second.body[1], at, ram_060BCC9C[1].size);
    transform_0601F2BC(ram_060BCC9C[2].at, at, m);
    add_to_layer(t->first.body[0], at);
    TOUCHES(t->first.body[0])
    set_sphere(t->first.body[0], at, ram_060BCC9C[2].size);
    transform_0601F2BC(ram_060BCCE8, at, m);
    transform_0601F224(at, t->aim_b, ram_0607FD10);
    add_target(t, t->aim_b, &t->flags_b[0], 0, at);
    add_target(t, t->aim_b, &t->flags_b[1], 0, at);
    add_target(t, t->aim_b, &t->flags_b[2], 0, at);
    transform_0601F2BC(ram_060BCC9C[3].at, at, m);
    TOUCHES(t->first.body[1])
    set_sphere(t->first.body[1], at, ram_060BCC9C[3].size);
    transform_0601F2BC(ram_060BCC84, at, m);
    transform_0601F224(at, t->place_a, ram_0607FD10);
    transform_0601F2BC(ram_060BCC90, at, m);
    transform_0601F224(at, t->place_b, ram_0607FD10);
    if ((*top_matrix)[11] < 0xfa00) draw_0609CA46((void *)0x2924a0, (void *)0x292bc0, t->turn, 0, 0);
    else if (is_in_view(*(long *)0x2924bc, *(long *)0x2924b8)) share_06023408((void *)0x29298c, shade_0609C96A(DEPTH));
}
