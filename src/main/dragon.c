/* 06007810 to 0600821C: the dragon's own task: how it begins, and what it does each time. The two long routines behind are of this file too */
#include "task.h"
typedef struct { long a[12]; } Twelve;
extern struct Settings {
    short how, flags;
    void *a, *second;                   /* 04 */
    long b;                             /* 0C */
    short unknown_10, unknown_12;       /* 10 */
} ram_0607FB0C;
typedef struct {
    short number, next;                 /* 00 */
    char unknown_04[68];
    short flags, other;                 /* 48 */
    long own_time;                      /* 4C */
} Way;
typedef struct Target { char unknown_00[1]; } Target;
typedef struct Rider Rider;
typedef struct Body Body;
extern void (*steps_0603EF84[])(Task *t);
extern long round, rider_only, difficulty, ram_06084BF0, ram_0607FBB8, ram_0607FB7C[3];
extern short ram_0607FB08, ram_0607FB9C, ram_0607FBBC;
extern long ram_06046154[], ram_0607FBC0[], ram_0607FBF0[], ram_0607FC80[], ram_0607FCB0[], ram_0607FCE0[], ram_0607FD10[];
extern Way ram_0607CF48;
extern Target targets[], *last_target;
extern TaskRoutine ram_0607FD40;
void copy_matrix(long *from, long *to);
Body *new_body(void);
int add_child(Body *parent, Body *b);
void start_part(Rider *t);
void set_light(long red, long green, long blue);
void set_dark(long red, long green, long blue);
void turn_light(short x, short y);
void ram_0600697E(Task *t);
void fall_down(Task *t);
void limit_06011330(Task *t);
void stay_on_way(Task *t);
void make_way_matrices(Task *t);
void move_wings(Task *t);
void make_flier_matrices(Task *t);
void tell_places(Task *t);
void lean_rider(Task *t);
void take_hits(Task *t);
void warn_06010E28(Task *t);
void draw_sight(Task *t);
void turn_0600C4F0(Task *t);
void step_06007FFE(Rider *t);
void steer_0600821C(Rider *t);
void fly_06008ED0(Rider *t);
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

/* the dragon at the start of an episode: where it stands, how it flies and its life */

typedef struct { short flags, next, now, unknown_06, moment, speed, time; } Staged;
typedef struct {
    short how, next, unknown_04, moment, unknown_08;        /* 00 */
    short unknown_0a[10];               /* 0A */
    long unknown_20[6];                 /* 20 */
    short unknown_38[24];
    short turned[3], unknown_6e[3], unknown_74[3], head[3]; /* 68 */
    short unknown_80;
    Staged all, trunk, left, right, neck;                   /* 82 */
    short unknown_c8, next_rider, rider, unknown_ce, rider_now, unknown_d2[2];       /* C6 */
    short bend[9], turned_by[9];        /* D6 */
    short form;                         /* FA */
} Dragon;
typedef struct {
    short how, next, unknown_04, moment, unknown_08, unknown_0a;        /* 00 */
    long x, y, z;                       /* 0C */
    short unknown_18[6];
    short turn[3];                      /* 24 */
} Course;
struct Body { char unknown_00[14]; char unknown_0e; };
struct Rider {
    char unknown_00[13], step, unknown_0e[6];
    long time;                          /* 14 */
    void *way;                          /* 18 */
    Dragon dragon;                      /* 1C */
    short unknown_118[20];
    Course course;                      /* 140 */
    char unknown_16c[4];
    char unknown_170[4];                /* 170 */
    short unknown_174, unknown_176, unknown_178;        /* 174 */
    short unknown_17a[5];
    Body *parts[3];                     /* 184 */
};

#define DRAGON(t) ((Dragon *)((char *)(t) + 28))
#define COURSE(t) ((Course *)((char *)(t) + 0x140))

#define START(course_, dragon_, x_, y_, z_, turn_, head_) \
    c->how = c->next = course_; \
    c->moment = 0; \
    d->how = d->next = dragon_; \
    d->moment = 0; \
    choose_06007810((Ship *)t); \
    c->x = x_; \
    c->y = y_; \
    c->z = z_; \
    c->turn[0] = 0; \
    c->turn[1] = turn_; \
    c->turn[2] = 0; \
    d->head[0] = 0; \
    d->head[1] = head_; \
    d->head[2] = 0; \
    d->unknown_74[0] = d->head[0]; \
    d->unknown_74[1] = d->head[1]; \
    d->unknown_74[2] = d->head[2];

#define CLEAR(s) \
    (s).flags = (s).next = (s).now = 0; \
    (s).moment = 0; \
    (s).speed = 256; \
    (s).time = 0;

#define LESS(a, b) ((a) < (b) ? (a) : (b))

/* more uses of d, c and t (278) than the compiler takes (250) when it's to be optimised, which the game's is: theirs must have had fewer. With
   MDL_USES=300 it is 0.96 */
void begin_06007880(Rider *t)
{
    Dragon *d = DRAGON(t);
    Course *c = COURSE(t);
    int i;

    t->time = 0;
    ram_0607FB0C.how = 0;
    ram_0607FB0C.flags = 0;
    ram_0607FB0C.unknown_12 = 0;
    d->rider = 0;
    d->next_rider = 0;
    d->rider_now = 0;
    switch (round) {
    case 1:
        START(4, 3, 128, 256, 0x700, 0, 0)
        d->form = 1;
        break;
    case 2:
        START(5, 7, 0, 256, 0x1400, 0x800, 0x800)
        d->form = 3;
        break;
    case 3:
        START(5, 7, 128, 256, 0x700, 0xc00, 0xc00)
        d->form = 5;
        break;
    case 4:
        START(5, 7, 0, -0x500, 0x1400, 0x800, 0x800)
        d->form = 6;
        break;
    case 5:
        START(4, 3, 0, 0, 0x700, 0, 0)
        d->form = 7;
        break;
    case 6:
        START(4, 3, 0, 0, 0x700, 0, 0)
        d->form = 8;
        break;
    case 7:
        START(4, 3, 0, 0, 0x700, 0, 0)
        d->form = 9;
        break;
    default:
        START(4, 3, 0, 0, 0x700, 0, 0x800)
        break;
    }
    if (rider_only) d->form = 16;
    c->unknown_08 = 0;
    d->unknown_0a[0] = 0;
    d->unknown_0a[1] = 0;
    d->unknown_0a[2] = 0;
    d->unknown_0a[3] = 0;
    d->unknown_0a[4] = 0;
    d->unknown_0a[5] = 0;
    d->unknown_0a[6] = 0;
    d->unknown_0a[7] = 0;
    d->unknown_0a[8] = 0;
    d->unknown_0a[9] = 0;
    d->unknown_20[0] = 0;
    d->unknown_20[1] = 0;
    d->unknown_20[2] = 0;
    d->unknown_20[3] = 0;
    d->unknown_20[4] = 0;
    d->unknown_20[5] = 0;
    d->unknown_6e[0] = 0;
    d->unknown_6e[1] = 0;
    d->unknown_6e[2] = 0;
    d->turned[0] = 0;
    d->turned[1] = 0;
    d->turned[2] = 0;
    t->unknown_176 = 0;
    t->unknown_178 = 0;
    t->unknown_170[0] = 8;
    t->unknown_170[1] = 0;
    t->unknown_170[2] = 8;
    t->unknown_170[3] = 0;
    ram_0607FBB8 = 0;
    if (ram_06084BF0) {
        switch (difficulty) {
        case 0:
            ram_0607FB9C = 384;
            ram_0607FB08 = ram_0607FB9C;
            break;
        case 1:
            ram_0607FB9C = 256;
            ram_0607FB08 = 256;
            break;
        case 2:
            ram_0607FB9C = 196;
            ram_0607FB08 = 196;
            break;
        }
    } else {
        switch (difficulty) {
        case 0:
            ram_0607FB9C = 384;
            ram_0607FB08 = LESS(ram_0607FB08 + 384, 384);
            break;
        case 1:
            ram_0607FB9C = 256;
            ram_0607FB08 = LESS(ram_0607FB08 + 128, 256);
            break;
        case 2:
            ram_0607FB9C = 196;
            ram_0607FB08 = LESS(ram_0607FB08 + 64, 196);
            break;
        }
    }
    d->unknown_80 = 0;
    CLEAR(d->all)
    CLEAR(d->trunk)
    CLEAR(d->left)
    CLEAR(d->right)
    CLEAR(d->neck)
    d->turned_by[0] = 0; d->bend[0] = 0;
    d->turned_by[1] = 0; d->bend[1] = 0;
    d->turned_by[2] = 0; d->bend[2] = 0;
    d->turned_by[3] = 0; d->bend[3] = 0;
    d->turned_by[4] = 0; d->bend[4] = 0;
    d->turned_by[5] = 0; d->bend[5] = 0;
    d->turned_by[6] = 0; d->bend[6] = 0;
    d->turned_by[7] = 0; d->bend[7] = 0;
    copy_matrix(ram_06046154, ram_0607FBC0);
    copy_matrix(ram_06046154, ram_0607FBF0);
    copy_matrix(ram_06046154, ram_0607FC80);
    copy_matrix(ram_06046154, ram_0607FCB0);
    copy_matrix(ram_06046154, ram_0607FCE0);
    copy_matrix(ram_06046154, ram_0607FD10);
    t->way = &ram_0607CF48;
    for (i = 0; i < 3; i++) t->parts[i] = new_body();
    t->parts[0]->unknown_0e = 0;
    add_child((void *)0, t->parts[0]);
    t->parts[1]->unknown_0e = 0;
    add_child((void *)0, t->parts[1]);
    t->parts[2]->unknown_0e = 0;
    add_child((void *)0, t->parts[2]);
    last_target = targets;
    ram_0607FB7C[0] = ram_0607FB7C[1] = ram_0607FB7C[2] = 0;
    start_part(t);
    set_light(16, 16, 16);
    set_dark(8, 8, 8);
    turn_light(0, 0);
    t->step = 1;
    ram_0607FBBC = 0;
    step_06007FFE(t);
}

void step_06007FFE(Rider *t)
{
    Dragon *d = DRAGON(t);
    Course *c = COURSE(t);

    if (!(ram_0607FB0C.flags & 1 && 1)) {
        switch (ram_0607FB0C.how) {
        case 0:
            ram_0607FB0C.flags = 0;
            break;
        case 1:
            d->next = 10;
            ram_0607FB0C.flags = 0;
            break;
        case 2:
            d->next = 3;
            c->next = 4;
            ram_0607FB0C.flags = 0;
            break;
        case 3:
            d->next = 7;
            c->next = 5;
            ram_0607FB0C.flags = 0;
            break;
        case 4:
            ram_0607FB0C.flags |= 1;
            c->next = 8;
            if (ram_0607FB0C.unknown_12 == 0) d->next = 10;
            else d->next = 12;
            choose_06007810((Ship *)t);
            break;
        case 5:
            ram_0607FB0C.flags |= 1;
            c->next = 9;
            if (ram_0607FB0C.unknown_12 == 0) d->next = 10;
            else {
                d->next = 12;
                ram_0607CF48.flags |= 4;
                ram_0607CF48.own_time = 0;
            }
            choose_06007810((Ship *)t);
            c->unknown_0a = 0;
            t->dragon.next_rider = ram_0607FB0C.b;
            break;
        }
    }
    d->how = d->next;
    d->moment = 0;
    c->how = c->next;
    c->moment = 0;
    if (d->form != 16) {
        if (ram_0607FBBC != 0) {
            d->form = ram_0607FBBC;
            ram_0607FBBC = 0;
        }
    }
    ram_0600697E((Task *)t);
    steer_0600821C(t);
    fly_06008ED0(t);
    stay_on_way((Task *)t);
    make_way_matrices((Task *)t);
    turn_0600C4F0((Task *)t);
    make_flier_matrices((Task *)t);
    tell_places((Task *)t);
    lean_rider((Task *)t);
    take_hits((Task *)t);
    warn_06010E28((Task *)t);
    if (d->how != 10 && d->how != 12 && t->time > 20) {
        draw_sight((Task *)t);
        (*ram_0607FD40)((Task *)t);
    }
}

void step_060081E4(Task *t)
{
    ram_0600697E(t);
    fall_down(t);
    limit_06011330(t);
    make_way_matrices(t);
    move_wings(t);
    make_flier_matrices(t);
    tell_places(t);
    lean_rider(t);
}
