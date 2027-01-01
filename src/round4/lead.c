/* 0609F5D0: two that go before the dragon, each along its own lists, and what is heard of them */
#include "foe.h"
typedef struct { long *x, *y, *z, unknown_0c[3]; } Course;
extern Course ram_060B2BCC[];
/* they are 24 bytes each */
#define COURSE(n) ((Course *)&((char *)ram_060B2BCC)[(char)((char)(n) * 24)])

void init_0609F5D0(Leader *t)
{
    t->shape = 0;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->place = 0;
    t->wait = 0;
}

void step_0609F5F2(Leader *t)
{
    short n = t->time;

    if (t->shape) {
        push_matrix();
        mul_top(ram_0607FC20);
        translate_top_x(COURSE(n)->x[t->place]);
        translate_top_y(COURSE(n)->y[t->place]);
        translate_top_z(COURSE(n)->z[t->place]);
        rotate_top_y(0x800);
        DRAW
        pop_matrix();
    }
    if (++t->place >= 600) {
        Sound *s;

        t->place = 599;
        s = &sounds[first_sound--];
        s->what = 25;
        s->side = 2;
        s->volume = 0;
        sounds[first_sound].what = -1;
    }
}

void play_0609F72C(Leader *t)
{
    PLAY(25, 127)
}

int length_0609FA54(void)
{
    return 842;
}

void init_0609FA5C(Leader *t)
{
    t->shape = 0;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->place = 0;
    t->wait = 0;
}

void step_0609FA7E(Leader *t)
{
    if (t->shape) {
        push_matrix();
        mul_top(ram_0607FC20);
        translate_top_x(((long *)0x2ca30c)[t->place]);
        translate_top_y(((long *)0x2cac6c)[t->place]);
        translate_top_z(((long *)0x2cb5cc)[t->place]);
        rotate_top_z(((short *)0x2cc88c)[t->place]);
        rotate_top_y(((short *)0x2cc3dc)[t->place]);
        rotate_top_x(((short *)0x2cbf2c)[t->place]);
        DRAW
        pop_matrix();
    }
    if (++t->place >= 600) t->place = 599;
}

void play_0609FBA4(Leader *t)
{
    int n;

    if (t->now == 0) {
        if ((n = t->place) < 200 || n > 400) PLAY(24, 127)
    }
}
