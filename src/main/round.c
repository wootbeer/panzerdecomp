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
typedef struct {
    short number, next;                 /* 00 */
    long unknown_04;
    long time;                          /* 08 */
    short angle[3], unknown_12;         /* 0C */
    long at[3];                         /* 14 */
    long unknown_20[4];
    long speed[3];                      /* 30 */
    long start[3];                      /* 3C */
    short unknown_48;
} Way;
extern Way ram_0607CF48;

typedef struct { short what; char side, volume; } Sound;
extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound;
typedef struct {
    char unknown_00[10];
    short unknown_0a, unknown_0c;       /* 0A */
    char unknown_0e[90];
    short shown[3], colour[3];          /* 68 */
    char unknown_74[18];
    short unknown_86;                   /* 86 */
    short unknown_88, time;             /* 88 */
} Turned;
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    Twelve first;                       /* 10 */
} ram_0607FB0C;
typedef struct Settings Settings;

int start_song(int n, int how);
void ram_0600697E(Task *t);
void ram_06010E80(Task *t);
void limit_06011330(Task *t);
void make_way_matrices(Task *t);
void move_wings(Task *t);
void make_flier_matrices(Task *t);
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

/* from 1C on */
typedef struct { char unknown_00[44]; long value; } Kept;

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

typedef struct {
    short flags, usual, now, unknown_06, mode;
} Choice;

typedef struct { TaskRoutine routine; long time; } Next;
typedef struct {
    long unknown_00;
    short time, unknown_06;             /* 04 */
    short angle[3], unknown_0e;         /* 08 */
    long at[3];                         /* 10 */
    long unknown_1c[4];
    Next *next;                         /* 2C */
} Following;
extern Following *ram_0607CFA4, *parts;
void add_following(Task *t, int n);

typedef struct {
    char unknown_00[13], step, unknown_0e[6];
    short colour;                       /* 14 */
} Fader;

typedef struct {
    short unknown_00[137];
    short unknown_112;                  /* 112 */
    short unknown_114[143];
    short unknown_232;                  /* 232 */
} Sets;
extern Sets register_sets;
extern char ram_060825E0[], ram_06082600;
extern long ram_06082358;
extern struct { long unknown_00[6], a, b; } ram_06081FD8;
void fade_06028050(void *to, long colour, int from, int n);
Task *add_task(Task *parent, TaskRoutine routine);
void ram_06015E10(Task *t);
void ram_0601AB6A(Task *t);
void ram_0601AF9C(Task *t);
void draw_shown(Task *t);
typedef struct {
    char unknown_00[20];
    long at[3];                         /* 14 */
    long unknown_20[11];
    void *what;                         /* 4C */
} Part;
typedef struct {
    char unknown_00[20];
    long *flags;                        /* 14 */
    long unknown_18[2];
    long power;                         /* 20 */
    long unknown_24[17];
    long distance;                      /* 68 */
    char unknown_6c[90];
    signed char kind, unknown_c7, away; /* C6 */
} Enemy;

typedef struct { long x, y, z; } At;
struct Keys { long unknown_00[6], a, b; };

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
    make_way_matrices(t);
    move_wings(t);
    make_flier_matrices(t);
    ram_06010710(t);
    ram_06011E92(t);
}

void limit_06011330(Task *task)
{
    Kept *k = (Kept *)((char *)task + 28);

    {
        long limit[1], v, *p;

        if ((v = *(p = &k->value)) > (limit[0] = ((Limited *)task)->limits->lowest)) *p = v;
        else *p = limit[0];
    }
    {
        long limit[1], v, *p;

        if ((v = *(p = &k->value)) < (limit[0] = ((Limited *)task)->limits->highest)) *p = v;
        else *p = limit[0];
    }
}

int is_reached_0601B328(void *a, int n)
{
    if (ram_0607CF48.number >= n) return 1;
    return 0;
}

/* the top byte of each: what shows how it went, up to 424 */
int copy_0602BC9C(short *from)
{
    int n = 424, rest;
    long *to = ram_06084B68[which + turning * 2];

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

/* 06006850: the next part of the way */
void start_part(Task *t, short n)
{
    Way *g = &ram_0607CF48;
    Following *p;

    ram_0607CFA4 = parts;
    p = ram_0607CFA4 + n;
    g->number = n;
    g->next = n + 1;
    g->unknown_04 = 0;
    g->time = p->time;
    g->unknown_48 = 0;
    g->start[0] = p->at[0];
    g->start[1] = p->at[1];
    g->start[2] = p->at[2];
    g->at[0] = p->at[0];
    g->at[1] = p->at[1];
    g->at[2] = p->at[2];
    g->angle[0] = p->angle[0];
    g->angle[1] = p->angle[1];
    g->angle[2] = p->angle[2];
    p++;
    g->speed[0] = (p->at[0] - g->at[0]) * p->time >> 8;
    g->speed[1] = (p->at[1] - g->at[1]) * p->time >> 8;
    g->speed[2] = (p->at[2] - g->at[2]) * p->time >> 8;
    add_following(t, n);
}

/* 06006922: a task for each entry of a list */
void add_following(Task *t, int n)
{
    Following *f = &ram_0607CFA4[n];
    Next *p = f->next;
    Task *u;

    if (p != 0) {
        while (p->routine != 0) {
            u = add_task(t, p->routine);
            *(long *)u->data = p->time;
            p++;
        }
    }
}

void step_06011A12(Fader *t)
{
    switch (t->step) {
    case 0:
        register_sets.unknown_232 = 119;
        register_sets.unknown_112 = 119, fade_06028050(ram_060825E0, 0xc210, t->colour, 4);
        t->step++;
    case 1:
        if (!ram_06082600) break;
        register_sets.unknown_112 = register_sets.unknown_232 = 0;
        *(long *)t = 0;
        break;
    }
}

void choose_0601226C(Choice *c)
{
    long held;
    struct Keys *k;

    if (c->mode == 4) {
        held = ram_06082358;
        k = (struct Keys *)&ram_06081FD8;
        if (k->a & held | k->b & held) c->now++;
    }
    if (c->flags & 2 ? 1 : 0) c->now = c->usual;
}

void choose_060122BC(Choice *c)
{
    long held;
    struct Keys *k;

    if (c->mode == 8) {
        held = ram_06082358;
        k = (struct Keys *)&ram_06081FD8;
        if (k->a & held | k->b & held) c->now++;
    }
    if (c->flags & 2 ? 1 : 0) c->now = c->usual;
}

void end_06015DE0(Task *t)
{
    t->routine = 0;
}

void step_06015DE6(Task *t)
{
    ram_06015E10(t);
    ram_0601AB6A(t);
    ram_0601AF9C(t);
    draw_shown(t);
}

/* why it can't be aimed at any more */
int is_over_0601BC86(Enemy *e)
{
    if (e->distance > 200) return 1;
    if (e->away != 0) {
        if (e->kind == 1) return 2;
        return 1;
    }
    if (e->power <= 0 && !(*e->flags & 16)) return 1;
    return 0;
}

/* 06004A06: a sign of three by five letters */
void draw_sign_06004A06(int x, int y, short n)
{
    unsigned short *from = (unsigned short *)(0x207218 + (short)(n * 30)), *to = (unsigned short *)0x25e06000 + (x + y * 64);

    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from++; to += 62;
    *to = *from++; to++; *to = *from++; to++; *to = *from;
}

#pragma inline(play_sound)
static void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

void warn_06010E28(Task *t)
{
    Turned *b = (Turned *)((char *)t + 28);

    if (b->unknown_86 == 0) {
        if (b->time == 20 || b->time == 21) play_sound(5);
    }
}

/* 0600BA0C */
void set_colours_0600BA0C(Task *t)
{
    Turned *b = (Turned *)((char *)t + 28);

    b->colour[1] = b->unknown_0c * 512 / 1020;
    b->colour[0] = b->unknown_0a * 341 / 1020;
    b->colour[2] = b->colour[1] / 2;
    b->shown[0] = b->colour[0];
    b->shown[1] = b->colour[1];
    b->shown[2] = b->colour[2];
}

/* 06011412 */
int set_06011412(short how, void *a, long b, char *from)
{
    Settings *s = &ram_0607FB0C;

    if ((s->flags & 1 ? 1 : 0) != 0) return 0;
    s->how = how;
    s->b = b;
    switch (how) {
    case 0:
    case 1:
    case 2:
    case 3:
        break;
    case 4:
        s->a = a;
        if (from) s->first = *(Twelve *)from;
        break;
    case 5:
        s->second = a;
        if (from) s->first = *(Twelve *)from;
        break;
    default:
        return 0;
    }
    return 1;
}
