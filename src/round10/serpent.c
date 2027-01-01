/* 06095198: the long one of the last episode: its parts follow each other along a line, seven that fly around it can be shot, and where it was hit */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)
typedef long Spot[3];
typedef struct {
    short n;
    Spot *a;                            /* 04: where the first point was, every so far */
    Spot *at;                           /* 08: where the points are */
    Spot *c;                            /* 0C: by how much the waves move them */
    long *d;                            /* 10: how far it is from each to the next */
    long length;                        /* 14 */
    short wave[3], step[3];             /* 18 */
} Path;
typedef struct {
    ENEMY_AT
    short life;                         /* 14E */
    short turn[3];                      /* 150 */
    short can_be_shot;                  /* 156 */
    struct Seven *hunter;               /* 158: who it was given to */
    Body body;                          /* 15C */
} Bird;
typedef struct {
    short now, count;                   /* 00 */
    long *at[3];                        /* 04 */
    long from[3];                       /* 10 */
    short *turn[3];                     /* 1C */
    short angle[3];                     /* 28 */
} Course;
typedef struct Serpent {
    ENEMY_AT
    Path path;                          /* 150 */
    short to_turn, can_turn;            /* 174: by how much from one part to the next */
    short life, unknown_17a, hits, unknown_17e; /* 178 */
    short *is_free;                     /* 180: for each of the seven */
    struct Seven **them;                /* 184 */
    Spot *places;                       /* 188 */
    Bird **birds;                       /* 18C */
    Body **bodies;                      /* 190 */
    Course course;                      /* 194 */
} Serpent;
typedef struct Seven {
    ENEMY_AT
    char unknown_14e[78];
    Bird *bird;                         /* 19C */
    short *can_be_shot;                 /* 1A0 */
    long *shown_at;                     /* 1A4 */
} Seven;
typedef struct { TASK Task *parent; char unknown_14[8]; long at[3]; char unknown_28[64]; long far; } Thrown;
typedef struct { TASK Task *parent; long at[3]; } Burst;
typedef struct {
    TASK
    Task *parent;
    void *look;                         /* 14 */
    long unknown_18;
    long at[3], by[3];                  /* 1C */
    long speed;                         /* 34 */
    short angle[2];                     /* 38 */
} Shot;
typedef struct { long now, unknown_04, life, shown; } Gauge;
extern Gauge ram_06082930;
extern long ram_06046154[12], ram_0607FD10[12];
extern char ram_0609B124[], ram_0609BFFC[], ram_0609C3D8[], ram_0609EE24[];
extern long ram_0609CAD4[32], ram_0609B018[8][3], ram_0609B078[8];
extern void *ram_0609CB54[12], *ram_0609CBB4[12];
extern short ram_0609AFF0[], ram_0609B154[10][3];
extern long ram_0609B098[8][3], ram_0609B1BC[];
extern void *ram_0609CB84[12];
void step_0601B678(Task *t);
void step_0601B890(Task *t);
void angles_of(long *v, short *angles);
long fixed_mul(long a, long b);
void translate(long *v, long *m);
void rotate_x(int a, long *m);
void rotate_y(int a, long *m);
void rotate_z(int a, long *m);
void *get_memory(void *t, int n);
void *get_clear_memory(void *t, int n, int size);
int init_path_0609015C(void *t, Path *p, int n, long length);
void follow_060904F4(Path *p, short (*angle)[3], long *at, short *first, short most);
void add_0609984C(void *t, long *at, long *speed);
void add_06099620(void *t, long *at, Place *hit);
void add_06099694(void *t, long *at, Place *hit);
void shoot_06096094(Bird *t);

typedef struct {
    ENEMY_AT
    short life, can_be_shot;            /* 14E */
    short unknown_152;
    Body body;                          /* 154 */
} Small;
typedef struct {
    ENEMY_AT
    short unknown_14e;
    Moving moving;                      /* 150 */
    long unknown_164[3];
    Body body;                          /* 170 */
} Light;
typedef struct {
    ENEMY_AT
    short unknown_14e[31];
    Task **them;                        /* 18C */
} Leader;
typedef struct {
    long at[3], speed[3], unknown_18;
    short angle[3], turn[3];            /* 1C */
    long more[3], unknown_34;           /* 28 */
} Part;
typedef struct { ENEMY_AT short unknown_14e[3]; Part *parts; } Parts;
typedef struct { long unknown_00, at[3], unknown_10[4]; void *shape; } Piece;
extern short ram_0609CBE4[4][2];
extern char ram_0609CE70[], ram_0609CE84[], ram_0609CE98[], ram_0609CEAC[], ram_0609CF10[], ram_0609CEC0[], ram_0609CED4[], ram_0609CEE8[], ram_0609CEFC[];
extern char ram_0609AF50[8][20], ram_0609D0EC[], ram_0609D128[], ram_0609D13C[], ram_0609D114[], ram_0609D150[], ram_0609D100[], ram_0609D164[], ram_0609D54C[], ram_0609D560[];
extern long ram_0609CF24[4][3];
extern long ram_0609D364[4][5];
extern long ram_0609D3B4[4][5];
extern long ram_0609D404[4][5];
extern long ram_0609D454[2][3];
extern long ram_0609D46C[];
extern Piece *ram_0609D574[224];
extern void *ram_0609D47C[];
extern Moment ram_0609D1C8[];
void step_0601BFFC(Task *t);
void transform_0601F2BC(long *v, long *to, long *m);
void set_box(Body *b, long *from, long *to, long size);
void share_06023408(void *shape, int colour);
long divide_06024D40(long a, long b);
void add_06099708(void *t, long *at, long *speed);
void add_06099784(void *t, long *at);
void add_06099988(void *t, long *at);
void add_0609816C(Task *t, long *at, void *shape, long n);
void break_060981C0(Small *t);

#define LIST_A(l) t->list_a = l; t->count_a = 0;
#define LIST_B(l) t->list_b = l; t->count_b = 0;

#define SMALL_CAN_HIT(how, power) { \
    Body *b; \
    b = &t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body.is_hit = 0; \
    t->body.tests = 1; }

void init_06095198(Bird *t)
{
    int n;

    t->shape = (void *)0x28538c;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = 0;
    t->life = 15;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    n = add_child(0, &t->body);
    t->turn[0] = 0;
    t->turn[1] = 0;
    t->turn[2] = 0;
    t->at[0] = ((Serpent *)t->parent)->at[0];
    t->at[1] = ((Serpent *)t->parent)->at[1];
    t->at[2] = ((Serpent *)t->parent)->at[2];
}

void keep_06095208(Bird *t)
{
    t->old_at[0] = t->at[0];
    t->old_at[1] = t->at[1];
    t->old_at[2] = t->at[2];
}

void step_06095238(Bird *t)
{
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(4, 32)
    set_sphere(&t->body, t->drawn_at, 1280);
    add_target(t, t->drawn_at, &t->can_be_shot, (short *)&t->hunter, t->drawn_at);
    show_on_radar(t->at, 374);
}

void hit_060952C8(Bird *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            t->life = 0;
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                t->life -= 5;
                break;
            case 6:
            case 7:
            case 8:
                t->life -= 3;
                PLAY(21, 127)
                break;
            }
            break;
        }
    }
    if (t->life <= 0) GO_ON(t, t->done = 6)
    if (t->parent->routine == 0) GO_ON(t, t->done = 5)
    if (((Serpent *)t->parent)->life <= 1) GO_ON(t, t->done = 5)
}

void break_060953FA(Bird *t)
{
    Burst *b = (Burst *)add_task(t, step_0601B678);

    b->at[0] = t->at[0];
    b->at[1] = t->at[1];
    b->at[2] = t->at[2];
    shoot_06096094(t);
    t->routine = 0;
}

/* when there is not much left of it, it is shown in other colours every second picture */
void draw_06095434(Bird *t)
{
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (t->shape) {
        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        m = top_matrix;
        t->drawn_at[0] = (*m)[9];
        t->drawn_at[1] = (*m)[10];
        t->drawn_at[2] = (*m)[11];
        if (t->age & 1 && t->life < 10) {
            long *move;
            long parts, places, depths;

            move = t->move;
            parts = 0;
            places = 0;
            depths = (long)&ram_0609AFF0[t->life];
            draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        } else {
            long *move;
            long parts, places, depths;

            move = t->move;
            parts = 0;
            places = 0;
            depths = 0;
            draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        }
        pop_matrix();
    }
}

/* it falls */
void fall_06095578(Bird *t)
{
    Motion *f = (Motion *)t->old_at;
    short a[3];

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    f->unknown_28[1] = -62;
    ADD(f->speed, f->unknown_28)
    ADD(f->at, f->speed)
    COPY(t->at, f->at)
    if (t->at[1] < 0) {
        GO_ON(t, t->done = 5)
        add_0609984C(t, t->at, 0);
    }
    if (t->shape) {
        long *move;
        long parts, places, depths;

        push_matrix();
        translate_top(t->at);
        rotate_top_y(a[1]);
        rotate_top_x(a[0]);
        rotate_top_z(a[2]);
        move = t->move;
        parts = 0;
        places = 0;
        depths = 0;
        draw_0602374C(t->shape, &move, t->now, &parts, &places, &depths);
        pop_matrix();
    }
}

#define COME_NEAR(x) \
    if (x > 0) { \
        if (x < 256) x = 0; \
        else x -= 256; \
    } else { \
        if (-x < 256) x = 0; \
        else x += 256; \
    }

#define SIGNED(a) (((a) & 4095) >= 2048 ? ((a) & 4095) - 4096 : (a) & 4095)
#define TURN_TO(a, to, most) \
    if (SIGNED((to) - (a)) < 0) { \
        if (SIGNED((to) - (a) + most) >= 0) a = to; \
        else a -= most; \
    } else { \
        if (SIGNED((to) - (a) - most) <= 0) a = to; \
        else a += most; \
    }
#define COME_TO_PLACE(x, to, most) \
    if (x > (to)) { \
        if (x - (to) < most) x = to; \
        else x -= most; \
    } else { \
        if ((to) - x < most) x = to; \
        else x += most; \
    }

/* each to its place at the long one's side, faster the further it is, looking at the dragon */
void go_060956C8(Bird *t)
{
    long m[12], to[3], d[3];
    short a[3];

    t->swing[0] = ((Serpent *)t->parent)->angle[0];
    t->swing[1] = ((Serpent *)t->parent)->angle[1];
    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    TURN_TO(t->angle[0], -a[0] - t->swing[0], 34)
    TURN_TO(t->angle[1], a[1] - t->swing[1], 34)
    t->angle[2] += (15 - t->life) * 17 + 34;
    if (t->parent->routine != 0 && ((Serpent *)t->parent)->life > 0) {
        COME_TO_PLACE(t->old_at[0], ram_0609B018[t->time & 7][0], 256)
        COME_TO_PLACE(t->old_at[1], ram_0609B018[t->time & 7][1], 256)
        COME_TO_PLACE(t->old_at[2], ram_0609B018[t->time & 7][2], 256)
        copy_matrix(ram_06046154, m);
        translate(((Serpent *)t->parent)->at, m);
        rotate_x(((Serpent *)t->parent)->angle[0], m);
        rotate_y(((Serpent *)t->parent)->angle[1], m);
        rotate_z(((Serpent *)t->parent)->angle[2], m);
        translate(t->old_at, m);
        to[0] = (*(Matrix *)m)[9];
        to[1] = (*(Matrix *)m)[10];
        to[2] = (*(Matrix *)m)[11];
        d[0] = abs((to[0] - t->at[0]) / 10) + ram_0609B078[t->time & 7];
        d[1] = abs((to[1] - t->at[1]) / 10) + ram_0609B078[t->time & 7];
        d[2] = abs((to[2] - t->at[2]) / 10) + ram_0609B078[t->time & 7];
        COME_TO_PLACE(t->at[0], to[0], d[0])
        COME_TO_PLACE(t->at[1], to[1], d[1])
        COME_TO_PLACE(t->at[2], to[2], d[2])
    } else GO_ON(t, t->done = 5)
}

/* around the long one, always closer */
void go_06095DC2(Bird *t)
{
    long m[12];
    short *a;

    t->angle[2] += 17;
    if (t->parent->routine == 0) return;
    t->turn[0] += t->time * 5 + 51;
    t->turn[2] += 51;
    a = t->turn;
    a[1] = (unsigned long)(SINES->sine[a[0] & 4095] << 9) >> 16;
    COME_NEAR(t->old_at[0])
    COME_NEAR(t->old_at[1])
    COME_NEAR(t->old_at[2])
    copy_matrix(ram_06046154, m);
    translate(((Serpent *)t->parent)->at, m);
    rotate_x(((Serpent *)t->parent)->angle[0], m);
    rotate_y(((Serpent *)t->parent)->angle[1], m);
    rotate_z(((Serpent *)t->parent)->angle[2], m);
    rotate_y(t->turn[1], m);
    rotate_z(t->turn[2], m);
    translate(t->old_at, m);
    t->at[0] = (*(Matrix *)m)[9];
    t->at[1] = (*(Matrix *)m)[10];
    t->at[2] = (*(Matrix *)m)[11];
}

void go_06095FAC(Bird *t)
{
    GO_ON(t, t->done = 6)
}

void turn_06095FD2(Bird *t)
{
    angles_of(t->speed, t->angle);
    t->angle[0] = -t->angle[0];
}

/* each away from the long one in a direction of its own */
void leave_06095FFC(Bird *t)
{
    long m[12];

    copy_matrix(ram_06046154, m);
    rotate_x(((Serpent *)t->parent)->angle[0], m);
    rotate_y(((Serpent *)t->parent)->angle[1], m);
    rotate_z(((Serpent *)t->parent)->angle[2], m);
    translate(ram_0609B098[(char)t->time], m);
    t->speed[0] = (*(Matrix *)m)[9];
    t->speed[1] = (*(Matrix *)m)[10];
    t->speed[2] = (*(Matrix *)m)[11];
}

/* ten shots at the dragon, each a little faster than the one before */
void shoot_06096094(Bird *t)
{
    long d[3];
    short a[3];
    long n, speed;
    int i;
    Shot *s;

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    PLAY(32, 127)
    speed = 1280;
    i = 0;
    do {
        s = (Shot *)add_task(t, step_0601B890);
        s->look = ram_0609B124;
        s->at[0] = t->at[0];
        s->at[1] = t->at[1];
        s->at[2] = t->at[2];
        s->speed = speed;
        s->angle[0] = ram_0609B154[i][0] + a[0];
        s->angle[1] = ram_0609B154[i][1] + a[1];
        s->by[1] = fixed_mul(s->speed, SINES->sine[s->angle[0] & 4095]);
        n = fixed_mul(s->speed, SINES->cosine[s->angle[0] & 4095]);
        s->by[0] = fixed_mul(n, SINES->sine[s->angle[1] & 4095]);
        s->by[2] = fixed_mul(n, SINES->cosine[s->angle[1] & 4095]);
        s->by[0] += ram_0607CF48.speed[0];
        s->by[1] += ram_0607CF48.speed[1];
        s->by[2] += ram_0607CF48.speed[2];
        speed += 64;
        i++;
    } while (speed < 1920);
}

int is_gone_0609622A(Thrown *t)
{
    if (t->far > 100) return 1;
    if (t->at[1] < 0) {
        t->at[1] = 0;
        add_0609984C(t, t->at, 0);
        return 1;
    }
    return 0;
}

void init_06096270(Serpent *t)
{
    int i, n;
    Course *p;

    t->shape = (void *)0x28704c;
    t->depths = 0;
    t->life = 256;
    t->unknown_17a = 0;
    t->move = (long *)0x290a58;
    t->unknown_146 = 28;
    t->is_free = get_memory(t, 7 * sizeof (short));
    t->them = get_clear_memory(t, 7, sizeof (Seven *));
    t->places = get_memory(t, 7 * sizeof (Spot));
    t->birds = get_clear_memory(t, 8, sizeof (Bird *));
    i = 0;
    do {
        t->is_free[i] = 1;
    } while (++i < 7);
    t->bodies = get_memory(t, 19 * sizeof (Body *));
    i = 0;
    do {
        t->bodies[i] = new_body();
        t->bodies[i]->place.group = 2;
        n = add_child(0, t->bodies[i]);
    } while (++i < 19);
    if (init_path_0609015C(t, &t->path, 12, 0x899) == 0) t->routine = 0;
    for (i = 12; i >= 0; i--) {
        t->path.a[i][0] = 0;
        t->path.a[i][1] = 0;
        t->path.a[i][2] = 0;
        t->path.c[i][0] = 0;
        t->path.c[i][1] = 0;
        t->path.c[i][2] = 0;
    }
    t->to_turn = t->can_turn = 341;
    t->swing[0] = t->swing[1] = t->swing[2] = 0;
    ((long *)&t->unknown_102[18])[0] = ((long *)&t->unknown_102[18])[1] = ((long *)&t->unknown_102[18])[2] = 0;
    p = &t->course;
    p->from[0] = 0;
    p->from[1] = 0;
    p->from[2] = 0;
    p->angle[0] = 0;
    p->angle[1] = 0;
    p->angle[2] = 0;
    p->at[0] = (long *)0x280000;
    p->at[1] = (long *)0x28057c;
    p->at[2] = (long *)0x280af8;
    p->turn[0] = (short *)0x281074;
    p->turn[1] = (short *)0x281332;
    p->turn[2] = (short *)0x2815f0;
    p->count = 351;
    p->now = 0;
    ram_06082940[0].shown++;
}

void show_life_06096452(Serpent *t)
{
    ram_06082930.shown = ram_06082930.life = t->life;
}

void move_0609648C(Serpent *t)
{
    Course *p = &t->course;

    t->at[0] = p->from[0] + p->at[0][p->now];
    t->at[1] = p->from[1] + p->at[1][p->now];
    t->at[2] = p->from[2] + p->at[2][p->now];
    t->angle[0] = p->angle[0] + p->turn[0][p->now];
    t->angle[1] = p->angle[1] + p->turn[1][p->now];
    t->angle[2] = p->angle[2] + p->turn[2][p->now];
    if (++p->now >= p->count) {
        t->old_at[0] = t->at[0];
        t->old_at[1] = t->at[1];
        t->old_at[2] = t->at[2];
        GO_ON(t, t->done++)
    }
}

/* the first seven parts can be hurt, the others can't */
void hit_06096562(Serpent *t)
{
    int i;

    for (i = 0; i < 7; i++) {
        if (t->bodies[i]->is_hit != 0) {
            switch (t->bodies[i]->hit.group) {
            case 0:
                break;
            case 1:
                add_06099620(t, t->bodies[i]->touched, &t->bodies[i]->hit);
                switch (t->bodies[i]->hit.c) {
                case 0:
                    t->life -= 1;
                    t->hits += 1;
                    break;
                case 6:
                case 7:
                case 8:
                    t->life -= 3;
                    t->hits += 3;
                    break;
                }
                break;
            }
        }
    }
    for (i = 7; i < 19; i++) {
        if (t->bodies[i]->is_hit != 0) {
            switch (t->bodies[i]->hit.group) {
            case 0:
                break;
            case 1:
                add_06099694(t, t->bodies[i]->touched, &t->bodies[i]->hit);
                switch (t->bodies[i]->hit.c) {
                case 0:
                    break;
                case 6:
                case 7:
                case 8:
                    break;
                }
                break;
            }
        }
    }
    if (t->life <= 0) {
        t->life = 0;
        PLAY(25, 127)
        {
            Sound *s = &sounds[first_sound--];

            s->what = 16;
            s->side = 2;
            s->volume = 0;
            sounds[first_sound].what = -1;
        }
        GO_ON(t, t->done = 5)
        LIST_A(ram_0609BFFC)
        LIST_B(ram_0609C3D8)
    } else {
        if (t->hits >= 5) {
            t->hits = 0;
            if (t->move != (long *)0x28cd68) PLAY(20, 127)
        }
    }
    ram_06082930.life = t->life;
}

void end_060967B2(Serpent *t)
{
    int i = 0;
    Serpent *p;

    do {
        FREE_BODY(t->bodies[i]);
    } while (++i < 19);
    p = (Serpent *)add_06015C7C(t->parent, ram_0609EE24);
    p->old_at[0] = t->at[0];
    p->old_at[1] = t->at[1];
    p->old_at[2] = t->at[2];
    break_060981C0((Small *)t);
    t->routine = 0;
}

void set_06096840(Serpent *t, short a)
{
    t->to_turn = a;
}

#define BODY_CAN_HIT(body, how, power) { \
    Body *b; \
    b = body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    body->is_hit = 0; \
    body->tests = 1; }

/* all of it, where it can be hit, and the seven places of its first part that can be shot at */
void show_06096848(Serpent *t)
{
    long box[7][3];
    long *places[20];
    long at[12][3];
    int i;

    places[0] = box[0];
    places[1] = box[1];
    places[2] = box[2];
    places[5] = box[3];
    places[6] = box[4];
    places[18] = box[5];
    places[19] = box[6];
    {
        short a[3];

        a[0] = t->angle[0] + t->swing[0];
        a[1] = t->angle[1] + t->swing[1];
        a[2] = t->angle[2] + t->swing[2];
        if (t->shape) {
            long *move;
            long parts, where, depths;

            push_matrix();
            translate_top(t->at);
            rotate_top_x((short)-a[0]);
            rotate_top_y(a[1]);
            rotate_top_z(a[2]);
            move = t->move;
            parts = (long)ram_0609B1BC;
            where = (long)places;
            depths = t->depths;
            draw_0602374C(t->shape, &move, t->now, &parts, &where, &depths);
            pop_matrix();
        }
    }
    {
        long from[3];
        short angle[12][3];
        long unused[12];

        transform_0601F224(box[4], from, ram_0607FD10);
        follow_060904F4(&t->path, angle, from, t->angle, t->can_turn);
        for (i = 0; i < 12; i++) {
            Matrix *m;

            push_matrix();
            translate_top(t->path.at[i]);
            rotate_top_y((short)(angle[i][1] + 2048));
            rotate_top_x(angle[i][0]);
            m = top_matrix;
            at[i][0] = (*m)[9];
            at[i][1] = (*m)[10];
            at[i][2] = (*m)[11];
            scale_top_x(ram_0609CAD4[(t->age + i) & 31]);
            scale_top_y(ram_0609CAD4[(t->age + i) & 31]);
            share_06023208(ram_0609CB54[i]);
            pop_matrix();
        }
    }
    if (t->life > 1) {
        for (i = 0; i < 7; i++) {
            add_to_layer(t->bodies[i], box[i]);
            BODY_CAN_HIT(t->bodies[i], 7, 32)
            set_sphere(t->bodies[i], box[i], 1280);
            t->places[i][0] = box[i][0];
            t->places[i][1] = box[i][1];
            t->places[i][2] = box[i][2];
            add_target(t, t->places[i], &t->is_free[i], &t->them[i], t->places[i]);
        }
    } else {
        for (i = 0; i < 7; i++) t->is_free[i] = 2;
    }
    for (i = 1; i < 12; i++) {
        add_to_layer(t->bodies[i + 6], at[i]);
        BODY_CAN_HIT(t->bodies[i + 6], 7, 32)
        set_sphere(t->bodies[i + 6], at[i], 768);
    }
    show_on_radar(t->at, 375);
    if (t->now == 10) PLAY(13, 127)
}

void draw_06096D30(Serpent *t)
{
    long box[7][3];
    long *places[20];
    long at[12][3];
    int i;

    places[0] = box[0];
    places[1] = box[1];
    places[2] = box[2];
    places[5] = box[3];
    places[6] = box[4];
    places[18] = box[5];
    places[19] = box[6];
    {
        short a[3];

        a[0] = t->angle[0] + t->swing[0];
        a[1] = t->angle[1] + t->swing[1];
        a[2] = t->angle[2] + t->swing[2];
        if (t->shape) {
            long *move;
            long parts, where, depths;

            push_matrix();
            translate_top(t->at);
            rotate_top_y(a[1]);
            rotate_top_x((short)-a[0]);
            rotate_top_z(a[2]);
            move = t->move;
            parts = (long)ram_0609B1BC;
            where = (long)places;
            depths = t->depths;
            draw_0602374C((void *)0x28a184, &move, t->now, &parts, &where, &depths);
            pop_matrix();
        }
    }
    {
        long from[3];
        short angle[12][3];
        long unused[12];

        transform_0601F224(box[4], from, ram_0607FD10);
        follow_060904F4(&t->path, angle, from, t->angle, t->can_turn);
        i = 0;
        do {
            Matrix *m;

            push_matrix();
            translate_top(t->path.at[i]);
            rotate_top_y((short)(angle[i][1] + 2048));
            rotate_top_x(angle[i][0]);
            m = top_matrix;
            at[i][0] = (*m)[9];
            at[i][1] = (*m)[10];
            at[i][2] = (*m)[11];
            share_06023208(ram_0609CB84[i]);
            pop_matrix();
        } while (++i < 12);
    }
}

/* when it is over its parts go dark one after the other */
void fade_06096F38(Serpent *t)
{
    short look[20];
    long box[7][3];
    long *places[20];
    long at[12][3];
    long old;
    int i, c;

    places[0] = box[0];
    places[1] = box[1];
    places[2] = box[2];
    places[5] = box[3];
    places[6] = box[4];
    places[18] = box[5];
    places[19] = box[6];
    c = (t->unknown_1e < 15 ? t->unknown_1e : 15) + 16;
    c = c << 10 | c << 5 | c | 0x8000;
    {
        short *p;

        for (p = look; p < look + 20; p++) *p = c;
    }
    {
        short a[3];

        a[0] = t->angle[0] + t->swing[0];
        a[1] = t->angle[1] + t->swing[1];
        a[2] = t->angle[2] + t->swing[2];
        if (t->shape) {
            long *move;
            long parts, where, depths;

            push_matrix();
            translate_top(t->at);
            rotate_top_y(a[1]);
            rotate_top_x((short)-a[0]);
            rotate_top_z(a[2]);
            move = t->move;
            parts = (long)ram_0609B1BC;
            where = (long)places;
            depths = (long)look;
            draw_0602374C((void *)0x28a184, &move, t->now, &parts, &where, &depths);
            pop_matrix();
        }
    }
    {
        long from[3];
        short angle[12][3];
        long unused[12];

        transform_0601F224(box[4], from, ram_0607FD10);
        follow_060904F4(&t->path, angle, from, t->angle, t->can_turn);
        old = t->unknown_17e;
        t->unknown_17e = t->unknown_1e;
        if (t->unknown_17e < 12) {
            for (i = 0; i < 12 - t->unknown_17e; i++) {
                Matrix *m;

                push_matrix();
                translate_top(t->path.at[i]);
                rotate_top_y((short)(angle[i][1] + 2048));
                rotate_top_x(angle[i][0]);
                m = top_matrix;
                at[i][0] = (*m)[9];
                at[i][1] = (*m)[10];
                at[i][2] = (*m)[11];
                share_06023408(ram_0609CBB4[i], (unsigned short)c);
                pop_matrix();
            }
            if (old != t->unknown_17e) {
                add_0609816C(t, t->path.at[i], ram_0609CBB4[i], i);
                if (i == 11) PLAY(26, 127)
            }
        } else GO_ON(t, t->done++)
    }
}

/* one of the birds for each place where there is none */
void send_06097252(Serpent *t)
{
    int i, k;
    Bird *bird;

    for (i = 0; i < 5; i++) {
        if (t->is_free[i] & 8 ? 1 : 0) {
            bird = 0;
            for (k = 0; k < 8; k++) {
                if (t->birds[k] != 0) {
                    bird = t->birds[k];
                    break;
                }
            }
            if (bird) {
                t->them[i]->shown_at = bird->drawn_at;
                t->them[i]->can_be_shot = &bird->can_be_shot;
                t->them[i]->bird = bird;
                bird->hunter = t->them[i];
                t->is_free[i] = 1;
            }
        }
    }
}

void swing_0609730A(Bird *t)
{
    short a[3];

    angles_of(t->speed, a);
    t->swing[0] = a[0];
    t->swing[1] = a[1];
}

void bend_06097348(Serpent *t)
{
    if (SIGNED(t->to_turn - t->can_turn) < 0) {
        if (SIGNED(t->to_turn - t->can_turn + 11) >= 0) t->can_turn = t->to_turn;
        else t->can_turn -= 11;
    } else {
        if (SIGNED(t->to_turn - t->can_turn - 11) <= 0) t->can_turn = t->to_turn;
        else t->can_turn += 11;
    }
}

void go_060973D4(Serpent *t)
{
    GO_ON(t, t->done = 5)
}

#define START_SHOT(x, y) \
    s = (Shot *)add_task(t, step_0601BFFC); \
    s->at[0] = t->at[0]; \
    s->at[1] = t->at[1]; \
    s->at[2] = t->at[2]; \
    s->speed = 1280; \
    s->angle[0] = x; \
    s->angle[1] = y; \
    s->by[1] = fixed_mul(s->speed, SINES->sine[s->angle[0] & 4095]); \
    n = fixed_mul(s->speed, SINES->cosine[s->angle[0] & 4095]); \
    s->by[0] = fixed_mul(n, SINES->sine[s->angle[1] & 4095]); \
    s->by[2] = fixed_mul(n, SINES->cosine[s->angle[1] & 4095]); \
    s->by[0] += ram_0607CF48.speed[0]; \
    s->by[1] += ram_0607CF48.speed[1]; \
    s->by[2] += ram_0607CF48.speed[2];

void shoot_060973FA(Small *t)
{
    Shot *s;
    long n;

    START_SHOT(-t->angle[0], t->angle[1])
}

/* at the dragon */
void shoot_060974E4(Small *t)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    START_SHOT(a[0], a[1])
}

/* past the dragon, on one of four sides */
void shoot_06097604(Small *t, long i)
{
    Shot *s;
    long n;
    long d[3];
    short a[3];

    d[0] = ram_0607FB70[0] - t->at[0];
    d[1] = ram_0607FB70[1] - t->at[1];
    d[2] = ram_0607FB70[2] - t->at[2];
    angles_of(d, a);
    a[0] += ram_0609CBE4[i & 3][0];
    a[1] += ram_0609CBE4[i & 3][1];
    START_SHOT(a[0], a[1])
}

/* those that are gone make room for others */
void forget_06097754(Leader *t)
{
    int i = 0;

    do {
        if (t->them[i] != 0) {
            if (t->them[i]->routine == 0) t->them[i] = 0;
        }
    } while (++i < 8);
}

void fill_06097794(Leader *t)
{
    int i = 0;

    do {
        if (t->them[i] == 0) t->them[i] = add_06015C7C(t, ram_0609AF50[i]);
    } while (++i < 8);
}

void add_060977FE(Small *t, long i)
{
    switch (i) {
    case 0:
        add_06015C7C(t, ram_0609CE70);
        break;
    case 1:
        add_06015C7C(t, ram_0609CE84);
        break;
    case 2:
        add_06015C7C(t, ram_0609CE98);
        break;
    case 3:
        add_06015C7C(t, ram_0609CEAC);
        break;
    case 4:
        add_06015C7C(t, ram_0609CF10);
        break;
    }
    if (t->age > 3600) {
        switch (i) {
        case 0:
            add_06015C7C(t, ram_0609CEC0);
            break;
        case 1:
            add_06015C7C(t, ram_0609CED4);
            break;
        case 2:
            add_06015C7C(t, ram_0609CEE8);
            break;
        case 3:
            add_06015C7C(t, ram_0609CEFC);
            break;
        }
    }
}

#define SMALL_CAN_HIT(how, power) { \
    Body *b; \
    b = &t->body; \
    b->place.c = how; \
    b->place.d = power; \
    if (t->from) { \
        b->place.at[0] = t->from[0]; \
        b->place.at[1] = t->from[1]; \
        b->place.at[2] = t->from[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
    t->body.is_hit = 0; \
    t->body.tests = 1; }
#define COME_FROM_PARENT \
    t->old_at[0] = ((Small *)t->parent)->old_at[0]; \
    t->old_at[1] = ((Small *)t->parent)->old_at[1]; \
    t->old_at[2] = ((Small *)t->parent)->old_at[2];

void init_060978BA(Small *t)
{
    t->shape = (void *)0x295338;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 0;
    t->depths = 0;
    t->life = 1;
    t->can_be_shot = 1;
    t->body.place.group = 2;
    add_child(0, &t->body);
    COME_FROM_PARENT
    t->speed[0] = 0;
    t->speed[1] = divide_06024D40(ram_0607FB70[1] - t->old_at[1], 20);
    t->speed[2] = 0;
    PLAY(18, 127)
}

void step_06097998(Small *t)
{
    if (t->body.is_hit == 0) {
        add_to_layer(&t->body, t->drawn_at);
        SMALL_CAN_HIT(4, 12)
        set_sphere(&t->body, t->drawn_at, 1280);
        show_on_radar(t->at, 373);
    }
}

void hit_06097A1A(Small *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            GO_ON(t, t->done++)
            break;
        case 1:
            PLAY(27, 127)
            switch (t->body.hit.c) {
            case 0:
                GO_ON(t, t->done++)
                break;
            case 6:
                GO_ON(t, t->done++)
                break;
            }
            break;
        }
    }
}

/* a trail behind it */
void trail_06097B04(Small *t)
{
    long v[3];

    if (t->unknown_1e > 6 && !(t->age & 1)) {
        v[0] = -t->speed[0] >> 9;
        v[1] = -t->speed[1] >> 9;
        v[2] = -t->speed[2] >> 9;
        add_06099708(t, t->at, v);
    }
}

void turn_06097B84(Small *t)
{
    angles_of(t->speed, t->angle);
    t->angle[0] = -t->angle[0];
}

void break_06097BB4(Small *t)
{
    long *v;

    add_06099708(t, t->at, (v = ram_0609CF24[0]));
    add_06099708(t, t->at, v + 3);
    add_06099708(t, t->at, v + 6);
    add_06099708(t, t->at, v + 9);
    t->routine = 0;
}

void add_06097C08(Small *t)
{
    add_06015C7C(t, ram_0609D0EC);
    if (t->age > 3600) {
        add_06015C7C(t, ram_0609D128);
        add_06015C7C(t, ram_0609D13C);
    }
    if (t->age > 6000) {
        add_06015C7C(t, ram_0609D114);
        add_06015C7C(t, ram_0609D150);
    }
    if (t->age > 8400) {
        add_06015C7C(t, ram_0609D100);
        add_06015C7C(t, ram_0609D164);
    }
}

#define COME_FROM_PARENT_NOW \
    t->old_at[0] = ((Small *)t->parent)->at[0]; \
    t->old_at[1] = ((Small *)t->parent)->at[1]; \
    t->old_at[2] = ((Small *)t->parent)->at[2];

void init_06097C88(Light *t)
{
    Moving *m = &t->moving;

    COME_FROM_PARENT_NOW
    t->body.place.group = 4;
    add_child(0, &t->body);
    SHOW(ram_0609D1C8, 8, 136, 0xf1d8)
    PLAY(17, 127)
}

void end_06097D16(Light *t)
{
    add_06099784(t, t->at);
}

void end_06097D48(Light *t)
{
    t->routine = 0;
}

void step_06097D4E(Light *t)
{
    if (t->body.is_hit == 0) {
        add_to_layer(&t->body, t->drawn_at);
        SMALL_CAN_HIT(1, 48)
        set_sphere(&t->body, t->drawn_at, 2560);
        show_on_radar(t->at, 373);
    }
}

void draw_06097DEC(Light *t)
{
    Matrix *m;

    push_matrix();
    translate_top(t->at);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    draw_moving(&t->moving);
    next_picture(&t->moving);
    pop_matrix();
}

void add_06097E2E(Small *t, long i)
{
    if (t->age < 3600) add_06015C7C(t, ram_0609D364[i]);
    else if (t->age < 12000) add_06015C7C(t, ram_0609D3B4[i]);
    else add_06015C7C(t, ram_0609D404[i]);
}

void draw_06097EC4(Small *t)
{
    long box[2][3];
    long *move;
    long parts, places, depths;
    short a[3];
    Matrix *m;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    if (!t->shape) return;
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    scale_top_x(ram_0609D46C[t->time]);
    move = 0;
    parts = 0;
    places = 0;
    depths = 0;
    draw_0602374C(((void **)t->shape)[t->age & 3], &move, 0, &parts, &places, &depths);
    transform_0601F2BC(ram_0609D454[0], box[0], (long *)top_matrix);
    transform_0601F2BC(ram_0609D454[1], box[1], (long *)top_matrix);
    pop_matrix();
    add_to_layer(&t->body, t->drawn_at);
    SMALL_CAN_HIT(1, 24)
    set_box(&t->body, box[0], box[1], 1280);
    show_on_radar(t->at, 373);
}

void init_06098094(Small *t)
{
    t->shape = ram_0609D47C;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->unknown_146 = 0;
    t->depths = 0;
    t->life = 1;
    t->body.place.group = 4;
    add_child(0, &t->body);
    COME_FROM_PARENT_NOW
    PLAY(14, 127)
}

void hit_06098128(Small *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 0:
            break;
        case 1:
            switch (t->body.hit.c) {
            case 0:
                break;
            case 6:
                break;
            }
            break;
        }
    }
}

void add_0609816C(Task *t, long *at, void *shape, long n)
{
    Small *p = (Small *)add_06015C7C(t, ram_0609D54C);

    p->old_at[0] = at[0];
    p->old_at[1] = at[1];
    p->old_at[2] = at[2];
    *(long *)&p->unknown_9c[4] = -31 - n * 2;
    p->shape = shape;
}

/* it breaks into parts that start where it was */
void break_060981C0(Small *t)
{
    Parts *p = (Parts *)add_06015C7C(t, ram_0609D560);
    int i;

    p->parts = get_memory(t, 224 * sizeof (Part));
    i = 0;
    do {
        p->parts[i].at[0] = t->at[0];
        p->parts[i].at[1] = t->at[1];
        p->parts[i].at[2] = t->at[2];
        p->parts[i].more[0] = 0;
        p->parts[i].more[1] = 0;
        p->parts[i].more[2] = 0;
        p->parts[i].speed[0] = 0;
        p->parts[i].speed[1] = 0;
        p->parts[i].speed[2] = 0;
        p->parts[i].turn[0] = 0;
        p->parts[i].turn[1] = 0;
        p->parts[i].turn[2] = 0;
        p->angle[0] = t->angle[0];
        p->angle[1] = t->angle[1];
        p->angle[2] = t->angle[2];
    } while (++i < 224);
}

void init_06098278(Parts *t)
{
    t->depths = 0;
}

/* not below the water */
void step_06098294(Parts *t)
{
    if (t->at[1] < 0) {
        t->at[1] = 0;
        add_06099988(t, t->at);
        GO_ON(t, t->done++)
    }
}

void draw_060982F0(Parts *t)
{
    short a[3];

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    share_06023408(t->shape, 65535);
    pop_matrix();
}

void nothing_0609836C(Parts *t)
{
}

#define COME_TO(x, to) \
    if (x > to) { \
        if (x - to < 2) x = to; \
        else x -= 2; \
    } else { \
        if (to - x < 2) x = to; \
        else x += 2; \
    }

/* one after the other they start to turn, and then to fall */
void draw_0609839C(Parts *t)
{
    int i;

    for (i = 0; i < 224; i++) {
        COME_TO(t->parts[i].turn[1], 0)
        COME_TO(t->parts[i].turn[0], ((i & 15) - 8) * 5)
        COME_TO(t->parts[i].turn[2], ((i & 15) - 8) * 8)
        t->parts[i].angle[1] += t->parts[i].turn[1];
        t->parts[i].angle[0] += t->parts[i].turn[0];
        t->parts[i].angle[2] += t->parts[i].turn[2];
        if (t->unknown_1e > i >> 2) continue;
        if (t->parts[i].at[1] <= 0) continue;
        if (i >> 4 < t->unknown_1e) {
            ADD(t->parts[i].speed, t->parts[i].more)
            ADD(t->parts[i].at, t->parts[i].speed)
        }
        push_matrix();
        translate_top(t->parts[i].at);
        rotate_top_y(t->angle[1]);
        rotate_top_x(t->angle[0]);
        rotate_top_z(t->angle[2]);
        translate_top(ram_0609D574[i]->at);
        rotate_top_y(t->parts[i].angle[1]);
        rotate_top_x(t->parts[i].angle[0]);
        rotate_top_z(t->parts[i].angle[2]);
        share_06023408(ram_0609D574[i]->shape, 65535);
        pop_matrix();
    }
}
