/* 060947F4-06095994: one with six arms. Each stands on its own until all of it breaks: two bits say what it does, and each has its own list of
   angles by which it opens and closes. What it does to one arm is called with the arm's number, by the lists */
#include "foe.h"
enum { CLOSES, OPENS, IS_OFF };
typedef struct {
    ENEMY_AT
    short unknown_14e;
    Matrix seen;                        /* 150: where it was drawn */
    short can_be_shot[6];               /* 180 */
    long (*tips)[3];                    /* 18C: of the arms, where they can be hit */
    signed char open[6];                /* 190: how far, 0-29 */
    short unknown_196;
    long (*places)[3];                  /* 198: what the arms do comes from there */
    struct { unsigned short a : 2, b : 2, c : 2, d : 2, e : 2, f : 2; } arms;       /* 19C */
    short life;                         /* 19E */
    short waited, unknown_1a2;          /* 1A0 */
    Body *body;                         /* 1A4 */
} Armed;
typedef struct { TASK Task *parent; void *kind; long unknown_18[23], at[3]; } Runner;
typedef struct { TASK Task *parent; short which; } Blow;
typedef struct { short x, y, z; } Point;
#define PLAY_FIRST(n, side_, loud) if (1) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = side_; \
    s->volume = loud; \
    sounds[first_sound].what = -1; \
}
extern long ram_06084BD8;
extern short ram_0607FB08;
extern Matrix ram_0607FD10;
extern long ram_060B6E20[], ram_060B6E58[], ram_060B6E88[], ram_060B6E9A[];
extern long ram_060B6EAC[6][3];
extern short ram_060B6EF4[6][3];
extern void *ram_060B6F18[6];
extern Point ram_060B6F30[6], ram_060B6F54[6];
Body *new_body(void);
void *get_memory(void *t, int n);
void give_back_memory(void *t, void *memory);
void turn_point_near(Point *from, long *to, Matrix *m);
int share_06023408(void *shape, unsigned short colour);
void run_06015C98(Task *t);
void step_060918EE(Task *t), step_06090E54(Task *t);
#pragma inline(draw_0609580C)
void draw_06095514(Armed *t), open_06095290(Armed *t);
void draw_0609580C(Armed *t), draw_06095820(Armed *t), draw_06095870(Armed *t), draw_06095890(Armed *t), draw_060958B0(Armed *t), draw_060958F4(Armed *t), draw_06095914(Armed *t), draw_06095934(Armed *t), draw_06095994(Armed *t);

void init_060947F4(Armed *t)
{
    int i;

    t->shape = (void *)0x287634;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = (long)ram_060B6E88;
    t->life = 256;
    t->body = new_body();
    t->waited = 0;
    for (i = 0; i < 6; i++) t->open[i] = 0;
    for (i = 0; i < 6; i++) t->can_be_shot[i] = 1;
    t->arms.a = CLOSES;
    t->arms.b = CLOSES;
    t->arms.c = CLOSES;
    t->arms.d = CLOSES;
    t->arms.e = CLOSES;
    t->arms.f = CLOSES;
    t->tips = get_memory(t, 72);
    t->places = get_memory(t, 72);
    if (t->time == 1) ram_06082940->shown++;
    t->body->place.group = 2;
    add_child(0, t->body);
    PLAY(24, 127)
}

void wait_06094988(Armed *t)
{
    if (++t->waited >= t->time) GO_ON(t, t->done++)
}

void step_060949C2(Armed *t)
{
    int i;

    add_to_layer(t->body, t->drawn_at);
    HARMS(t->body, 4, 30, t->speed)
    t->body->is_hit = 0;
    t->body->tests = 1;
    set_sphere(t->body, t->drawn_at, 7680);
    for (i = 0; i < 6; i++) add_target(t, t->tips[i], &t->can_be_shot[i], 0, t->tips[i]);
    show_on_radar(t->at, 375);
    if (ram_06084BD8 == 1 || ram_0607FB08 < 0) PLAY_FIRST(24, 2, 0)
}

#define BREAK_UP { \
    GO_ON(t, t->done = 2) \
    t->list_a = ram_060B6E20; \
    t->count_a = 0; \
    t->list_b = ram_060B6E58; \
    t->count_b = 0; \
    t->list_c = 0; \
    t->depths = (long)ram_060B6E88; }
void hit_06094B2C(Armed *t)
{
    if (t->body->is_hit != 0 && t->body->hit.group == 1) {
        if (t->body->hit.c == 0) {
            t->life--;
            if (t->life <= 0) BREAK_UP
            else t->depths = (long)ram_060B6E9A;
        } else if (t->body->hit.c == 6) {
            t->life -= 5;
            if (t->life <= 0) BREAK_UP
            else t->depths = (long)ram_060B6E9A;
        }
    } else t->depths = (long)ram_060B6E88;
}

void add_06094C2C(Armed *t, void *kind, short i)
{
    Runner *p = (Runner *)add_task(t, run_06015C98);

    transform_0601F224(t->places[i], p->at, ram_0607FD10);
    p->kind = kind;
}

void add_06094C70(Armed *t)
{
    int i;

    for (i = 0; i < 4; i++) {
        Blow *p = (Blow *)add_task(t, step_06090E54);
        p->which = i;
    }
    PLAY(25, 127)
}

/* the arms come off, and then the rest goes up */
void break_06094D00(Armed *t)
{
    int i;
    Puff *p;
    Cloud *c;

    for (i = 0; i < 6; i++) {
        Piece *a = (Piece *)add_task(t, step_060922AC);

        transform_0601F224(t->places[i], a->at, ram_0607FD10);
        a->speed[0] = ram_060B6EAC[i][0] + ram_0607CF48.speed[0];
        a->speed[1] = 768;
        a->speed[2] = ram_060B6EAC[i][2] + ram_0607CF48.speed[2];
        a->pull[1] = -48;
        a->spin[0] = ram_060B6EF4[i][0];
        a->spin[1] = ram_060B6EF4[i][1];
        a->spin[2] = ram_060B6EF4[i][2];
        a->shape = ram_060B6F18[i];
        p = (Puff *)add_task(t, step_0601B678);
        p->at[0] = a->at[0];
        p->at[1] = a->at[1];
        p->at[2] = a->at[2];
        p = (Puff *)add_task(t, break_0601B748);
        p->at[0] = a->at[0];
        p->at[1] = a->at[1];
        p->at[2] = a->at[2];
    }
    t->arms.a = IS_OFF;
    t->arms.b = IS_OFF;
    t->arms.c = IS_OFF;
    t->arms.d = IS_OFF;
    t->arms.e = IS_OFF;
    t->arms.f = IS_OFF;
    PUFF(Cloud, c, step_060918EE)
    *(long *)&t->unknown_9c[72] = 0;
    *(long *)&t->unknown_9c[76] = 0;
    *(long *)&t->unknown_9c[80] = 0;
    PLAY(26, 127)
    ram_06082940->gone++;
}

void end_06094EB6(Armed *t)
{
    Sound *s;

    free_body(t->body);
    give_back_memory(t, t->tips);
    give_back_memory(t, t->places);
    s = &sounds[first_sound--];
    s->what = 24;
    s->side = 2;
    s->volume = 0;
    sounds[first_sound].what = -1;
    t->routine = 0;
}

void nothing_06094F30(Armed *t)
{
}

void open_06094F34(Armed *t, short i)
{
    switch (i) {
    case 0:
        if (t->arms.a != IS_OFF) t->arms.a = OPENS;
        break;
    case 1:
        if (t->arms.b != IS_OFF) t->arms.b = OPENS;
        break;
    case 2:
        if (t->arms.c != IS_OFF) t->arms.c = OPENS;
        break;
    case 3:
        if (t->arms.d != IS_OFF) t->arms.d = OPENS;
        break;
    case 4:
        if (t->arms.e != IS_OFF) t->arms.e = OPENS;
        break;
    case 5:
        if (t->arms.f != IS_OFF) t->arms.f = OPENS;
        break;
    }
}

void close_0609501A(Armed *t, short i)
{
    switch (i) {
    case 0:
        if (t->arms.a != IS_OFF) t->arms.a = CLOSES;
        break;
    case 1:
        if (t->arms.b != IS_OFF) t->arms.b = CLOSES;
        break;
    case 2:
        if (t->arms.c != IS_OFF) t->arms.c = CLOSES;
        break;
    case 3:
        if (t->arms.d != IS_OFF) t->arms.d = CLOSES;
        break;
    case 4:
        if (t->arms.e != IS_OFF) t->arms.e = CLOSES;
        break;
    case 5:
        if (t->arms.f != IS_OFF) t->arms.f = CLOSES;
        break;
    }
}

void nothing_06095116(Armed *t)
{
}

void draw_0609511A(Armed *t)
{
    short a[3];
    Matrix *m;
    int i;

    TURNED(a)
    m = top_matrix;
    for (i = 0; i < 6; i++) turn_point_near(&ram_060B6F30[i], t->tips[i], m);
    for (i = 0; i < 6; i++) turn_point_near(&ram_060B6F54[i], t->places[i], m);
    copy_matrix((long *)m, t->seen);
    if (t->drawn_at[2] <= 0x6400) draw_06095514(t);
    else draw_06095514(t);
    open_06095290(t);
    pop_matrix();
}

void open_06095290(Armed *t)
{
    if (t->arms.a == OPENS) {
        if (++t->open[0] >= 30) t->open[0] = 29;
    } else if (t->arms.a == CLOSES) {
        if (--t->open[0] <= 0) t->open[0] = 0;
    }
    if (t->arms.b == OPENS) {
        if (++t->open[1] >= 30) t->open[1] = 29;
    } else if (t->arms.b == CLOSES) {
        if (--t->open[1] <= 0) t->open[1] = 0;
    }
    if (t->arms.c == OPENS) {
        if (++t->open[2] >= 30) t->open[2] = 29;
    } else if (t->arms.c == CLOSES) {
        if (--t->open[2] <= 0) t->open[2] = 0;
    }
    if (t->arms.d == OPENS) {
        if (++t->open[3] >= 30) t->open[3] = 29;
    } else if (t->arms.d == CLOSES) {
        if (--t->open[3] <= 0) t->open[3] = 0;
    }
    if (t->arms.e == OPENS) {
        if (++t->open[4] >= 30) t->open[4] = 29;
    } else if (t->arms.e == CLOSES) {
        if (--t->open[4] <= 0) t->open[4] = 0;
    }
    if (t->arms.f == OPENS) {
        if (++t->open[5] >= 30) t->open[5] = 29;
    } else if (t->arms.f == CLOSES) {
        if (--t->open[5] <= 0) t->open[5] = 0;
    }
}

void draw_06095474(Armed *t)
{
    draw_0609580C(t);
    push_matrix();
    draw_06095890(t);
    pop_matrix();
    push_matrix();
    draw_060958B0(t);
    pop_matrix();
    push_matrix();
    draw_060958F4(t);
    pop_matrix();
    push_matrix();
    draw_06095914(t);
    pop_matrix();
    push_matrix();
    draw_06095820(t);
    pop_matrix();
    push_matrix();
    draw_06095870(t);
    pop_matrix();
    push_matrix();
    draw_06095934(t);
    pop_matrix();
    push_matrix();
    draw_06095994(t);
    pop_matrix();
}

#define ARM(name, i, at, z, y, x, shape) \
    push_matrix(); \
    if (t->arms.name != IS_OFF) { \
        translate_top((long *)at); \
        rotate_top_z(((short *)z)[t->open[i]]); \
        rotate_top_y(((short *)y)[t->open[i]]); \
        rotate_top_x(((short *)x)[t->open[i]]); \
        share_06023408((void *)shape, *(short *)t->depths); \
    } \
    pop_matrix();
void draw_06095514(Armed *t)
{
    draw_0609580C(t);
    ARM(a, 0, 0x2876bc, 0x2881d0, 0x288194, 0x288158, 0x2875d4)
    ARM(b, 1, 0x2876e8, 0x28811c, 0x2880e0, 0x2880a4, 0x2875e4)
    ARM(c, 2, 0x287798, 0x288068, 0x28802c, 0x287ff0, 0x287624)
    ARM(d, 3, 0x28776c, 0x287fb4, 0x287f78, 0x287f3c, 0x287614)
    ARM(e, 4, 0x287664, 0x288338, 0x2882fc, 0x2882c0, 0x2875b4)
    ARM(f, 5, 0x287690, 0x288284, 0x288248, 0x28820c, 0x2875c4)
    push_matrix();
    draw_06095934(t);
    pop_matrix();
    push_matrix();
    draw_06095994(t);
    pop_matrix();
}

void draw_0609580C(Armed *t)
{
    share_06023408((void *)0x2875a4, *(short *)t->depths);
}

void draw_06095820(Armed *t)
{
    translate_top((long *)0x287664);
    share_06023408((void *)0x2875b4, *(short *)t->depths);
}

void draw_06095870(Armed *t)
{
    translate_top((long *)0x287690);
    share_06023408((void *)0x2875c4, *(short *)t->depths);
}

void draw_06095890(Armed *t)
{
    translate_top((long *)0x2876bc);
    share_06023408((void *)0x2875d4, *(short *)t->depths);
}

void draw_060958B0(Armed *t)
{
    translate_top((long *)0x2876e8);
    share_06023408((void *)0x2875e4, *(short *)t->depths);
}

void draw_060958F4(Armed *t)
{
    translate_top((long *)0x287798);
    share_06023408((void *)0x287624, *(short *)t->depths);
}

void draw_06095914(Armed *t)
{
    translate_top((long *)0x28776c);
    share_06023408((void *)0x287614, *(short *)t->depths);
}

void draw_06095934(Armed *t)
{
    translate_top((long *)0x287740);
    rotate_top_y(((short *)0x28849c)[t->now]);
    share_06023408((void *)0x287604, *(short *)t->depths);
}

void draw_06095994(Armed *t)
{
    translate_top((long *)0x287714);
    rotate_top_y(((short *)0x28844c)[t->now]);
    share_06023408((void *)0x2875f4, *(short *)t->depths);
}
