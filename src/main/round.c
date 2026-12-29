/* 06007810, 060081E4, 06011330, 0601400E, 0602BC9C, 0602BDF4, 0602C58C: odds and ends of a round. */
#include "task.h"

typedef struct {
    char state, unknown_01, unknown_02;
} Files;

extern Files files;
extern char ram_06081D1A;
extern char ram_06086D19, ram_06086D1B;
extern signed char turning, which;
extern long *ram_06084B68[];
extern struct { long a[6]; } ram_0608239C;
extern long ram_06084BC8;
extern void (*steps_0603EF84[])(Task *t);
extern short ram_0607CF48;

int start_song(int n, int how);
void ram_0600697E(Task *t);
void ram_06010E80(Task *t);
void limit_06011330(Task *t);
void ram_060104AC(Task *t);
void ram_0601136C(Task *t);
void ram_060105F4(Task *t);
void ram_06010710(Task *t);
void ram_06011E92(Task *t);

typedef struct {
    char unknown_00[32];
    short unknown_20;                   /* 20 */
    char unknown_22[286];
    short unknown_140, unknown_142;     /* 140 */
    short unknown_144;
} Ship;

typedef struct {
    char unknown_00[13], step, unknown_0e[6];
    long time;                          /* 14 */
} Stepped;

typedef struct {
    char unknown_00[32];
    long lowest, unknown_24, highest;   /* 20 */
} Limits;

typedef struct {
    char unknown_00[24];
    Limits *limits;                     /* 18 */
    long unknown_1c[11];
    long value;                         /* 48 */
} Limited;

typedef struct {
    char unknown_00[28];
    short unknown_1c[126];
    short colours[15];                  /* 118 */
} Coloured;

typedef struct {
    char unknown_00[84];
    long from[4][3];                    /* 54 */
    long distance;                      /* 84 */
} Seen;

#define HIGHER(a, b) ((a) > (b) ? (a) : (b))
#define LOWER(a, b) ((a) < (b) ? (a) : (b))

void choose_06007810(Ship *s)
{
    switch (s->unknown_140) {
    case 0:
    case 1:
    case 2:
    case 4:
        s->unknown_20 = 3;
        s->unknown_144 = 4;
        break;
    case 3:
    case 5:
    case 6:
        s->unknown_20 = 7;
        s->unknown_144 = 5;
        break;
    }
}

void step_06007856(Stepped *t)
{
    (*steps_0603EF84[t->step])((Task *)t);
    t->time++;
}

void step_060081E4(Task *t)
{
    ram_0600697E(t);
    ram_06010E80(t);
    limit_06011330(t);
    ram_060104AC(t);
    ram_0601136C(t);
    ram_060105F4(t);
    ram_06010710(t);
    ram_06011E92(t);
}

void limit_06011330(Task *task)
{
    Limited *t = (Limited *)task;

    t->value = HIGHER(t->value, t->limits->lowest);
    t->value = LOWER(t->value, t->limits->highest);
}

void set_colours_06013FD8(Coloured *t)
{
    int i;

    for (i = 0; i < 15; i++) t->colours[i] = 0xc210;
}

void set_0601400E(Seen *t)
{
    *(long *)((char *)t + 84) = 0;
    *(long *)((char *)t + 88) = 0;
    *(long *)((char *)t + 92) = 768;
    *(long *)((char *)t + 96) = 0;
    *(long *)((char *)t + 100) = 0;
    *(long *)((char *)t + 104) = 768;
    *(long *)((char *)t + 108) = 0;
    *(long *)((char *)t + 112) = 0;
    *(long *)((char *)t + 116) = 768;
    *(long *)((char *)t + 120) = 0;
    *(long *)((char *)t + 124) = 0;
    *(long *)((char *)t + 128) = 1280;
}

int is_reached_0601B328(void *a, int n)
{
    if (ram_0607CF48 >= n) return 1;
    return 0;
}

/* the top byte of each: what shows how it went, up to 424 */
int copy_0602BC9C(short *from)
{
    long *to = ram_06084B68[which + turning * 2];
    int n = 424, rest;

    while (*to < 0) {
        *to &= 0x80ffffff;
        to++;
        if (--n == 0) return 323;
    }
    rest = 323 - n;
    if (from) {
        while (n--) {
            *to = (*from & 127) << 24 | *to & 0x80ffffff;
            to++;
            from++;
        }
    }
    return rest;
}

void stop_0602BDF4(void)
{
    ram_0608239C.a[0] = 0;
    ram_0608239C.a[1] = 0;
    ram_0608239C.a[2] = 0;
    ram_0608239C.a[3] = 0;
    ram_0608239C.a[4] = 0;
    ram_0608239C.a[5] = 0;
    ram_06084BC8 = 0;
    start_song(0, 0);
}

void end_when_quiet(Task *t)
{
    Files *f;

    if (ram_06086D19 || ram_06086D1B) return;
    f = &files;
    f->unknown_01 = 2;
    ram_06081D1A = 0;
    t->routine = 0;
}
