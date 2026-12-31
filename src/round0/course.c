/* 060904E8: the training course: groups of targets come by, faster while the button is held, and what is hit or missed counts */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { short a, b, number; void *list; long *at; long unknown_10; } Start;     /* what a target begins with */
typedef struct { long is_counted, is_over, how; Start start; } Slot;    /* one target of a group; how: 0-1 shot, 2 run into, 3 missed */
typedef struct Group {
    TASK
    Task *parent;
    long unknown_14;
    long wait;                          /* 18 */
    unsigned long next_target, next_way;        /* 1C: where the lists below are */
    long number, kind;                  /* 24 */
    long form, count;                   /* 2C */
    Slot *slots[8];                     /* 34 */
} Group;
typedef struct {
    TASK
    Task *parent;
    long unknown_14[2];
    long way;                           /* 1C: the way's number, as last seen */
    unsigned long next_kind, next_count, next_form, next_size;  /* 20 */
    long drained;                       /* 30: adds up to 0x9000, then a point of life goes */
    Task *groups[3];                    /* 34 */
    long is_told;                       /* 40 */
} Course;
typedef struct {
    TASK
    Task *parent;
    Slot *slot;                         /* 14 */
    char unknown_18[312];
    long at[3];                         /* 150 */
    long kind, number, way;             /* 15C */
} Starter;
typedef struct {
    ENEMY_AT
    short unknown_14e;
    Body *body;                         /* 150 */
    short can_be_shot, unknown_156;     /* 154 */
    Slot *slot;                         /* 158 */
    long kind, how;                     /* 15C */
} Target;
typedef struct { long *first; void *shape; long radius; char how, power, burst; } Kind;
typedef struct { Course *course; long rounds, speed; Slot *next; char slots[8176]; } Pool;
typedef struct { TASK Task *parent; void *list; } Runner;
typedef struct { TASK Task *parent; long at[3], speed[3]; } Puff;
typedef struct { char unknown_00[524], unknown_20c[32]; long buttons[16]; } Input;
extern Pool ram_06049F20[1];
extern Slot ram_0604BF20[];            /* after it */
extern Input input;
extern long ram_06081DA0, ram_06082930, ram_06082358[], ram_0607CF94, ram_06045DFC[];
extern long ram_0607FB78;
extern short ram_0607FB08, ram_0607FB9C;        /* the dragon's life, and the most it can have */
extern unsigned short text_base;
extern long text_x, text_y;
extern char ram_0609AC14[], ram_0609AC1C[];
extern char ram_0609AC22[], ram_0609CCA2[], ram_0609CE82[], ram_0609CF42[], ram_0609D1C2[], ram_0609D282[], ram_0609D3C2[], ram_0609D422[], ram_0609D6A2[], ram_0609D822[], ram_0609D9C2[];
extern long ram_0609D9E4[19], ram_0609DA30[13], ram_0609DD58[30], ram_0609DDD0[16], ram_0609DE10[], ram_0609DE40[38];
typedef struct { long at[3]; } Spot;
typedef struct { Spot of[7]; } Form;
extern Form ram_0609DA64[];               /* where the targets of a group stand */
extern long (*ram_060A2480[])[3];
extern Kind *ram_0609DF98[];
extern long ram_0609DFF8[], ram_0609E018[];
void copy_later(void *from, void *to, int n);
void take_back_buttons(void);
void run_06015C98(Task *t);
int print_060274F4(char *s, ...);
Task *add_task_before(void *parent, void *routine);
void step_0609036C(Puff *t);
void step_06090410(Puff *t);
void step_0601B678(Task *t);
void break_0601B748(Task *t);
void run_060906D2(Group *t);
void start_06090CEC(Starter *t);
void begin_06090D8C(Starter *t, Target *e);
void show_pictures(int kind);
long next_kind(Course *t);
long next_count(Course *t);
void next_form(Course *t, Group *g);
void drain_life(Course *t);
void change_speed(void);
void show_score(void);
Slot *new_slot(void);
void place_start(long *to, int form, int number);
long next_target(Group *t);
long next_way(Group *t);
#define MOST 99999999
#define ADD_SCORE(n) if ((score->a += n) > MOST) score->a = MOST;
#define SCORE(n) if ((ram_06082940->a += n) > MOST) ram_06082940->a = MOST;

void run_060904E8(Course *t)
{
    Pool *pool = ram_06049F20;
    Way *way = &ram_0607CF48;
    int i, is_free;

    switch (t->step) {
    case 0:
        ram_06081DA0 = 2;
        {
            Counts *c = ram_06082940;
            c->a = 0;
            c->shown = 0;
            c->gone = 0;
        }
        {
            Pool *p = pool;
            p->speed = 0x1000;
            p->rounds = 0;
            p->next = (Slot *)((unsigned long)((char *)p + 19) / 4 * 4);
        }
        input.buttons[2] = 4;
        input.buttons[0] = 0;
        input.buttons[1] = 2;
        input.buttons[14] = 0;
        input.buttons[13] = 0;
        input.buttons[12] = 0;
        ram_06082930 = 1;
        show_pictures(0);
        t->way = way->number;
        t->groups[0] = 0;
        t->groups[1] = 0;
        t->groups[2] = 0;
        t->step++;
        break;
    case 1:
        if (way->number < 2) break;
        way->flags |= 4;
        t->step++;
    case 2:
        is_free = 1;
        i = 0;
        do {
            if (t->groups[i]) {
                is_free = 0;
                break;
            }
            i++;
        } while (i < 3);
        if (is_free) {
            long kind = next_kind(t);
            long count, wait;

            show_pictures(kind);
            count = next_count(t);
            wait = 0;
            for (i = 0; i < count; i++) {
                Group *g = (Group *)add_task(t, run_060906D2);

                g->number = i;
                g->kind = kind;
                next_form(t, g);
                t->groups[i] = (Task *)g;
                g->wait = wait;
                wait += 24;
            }
        }
        drain_life(t);
        change_speed();
        show_score();
        if (ram_0607FB08 < 0) {
            take_back_buttons();
            ram_06082930 = 0;
        }
        if (t->is_told != 1 && ram_0607FB08 <= 30) {
            Runner *r = (Runner *)add_task(t, run_06015C98);

            r->list = ram_06045DFC;
            t->is_told = 1;
        }
        if (!(ram_06082940->a & 0x3fff)) t->is_told = 0;
        if (way->number != t->way) pool->rounds++;
        break;
    case 3:
        break;
    }
}

void run_060906D2(Group *t)
{
    int i, all;
    Counts *score;

    if (--t->wait >= 0) return;
    switch (t->step) {
    case 0:
        for (i = 0; i < t->count; i++) {
            Starter *s = (Starter *)add_task_before(t, start_06090CEC);

            t->slots[i] = new_slot();
            t->slots[i]->is_counted = 0;
            s->slot = t->slots[i];
            s->kind = next_target(t);
            s->way = next_way(t);
            s->number = i;
            place_start(s->at, t->form, s->number);
        }
        t->step++;
    case 1:
        all = 1;
        for (i = 0, score = ram_06082940; i < t->count; i++) {
            if (!t->slots[i]->is_counted) {
                if (t->slots[i]->is_over == 1) {
                    switch (t->slots[i]->how) {
                    case 0:
                        ADD_SCORE(200)
                        ram_0607FB08 += 3;
                        break;
                    case 1:
                        ADD_SCORE(100)
                        ram_0607FB08 += 12;
                        break;
                    case 2:
                        ADD_SCORE(50)
                        break;
                    case 3:
                        break;
                    }
                    t->slots[i]->is_counted = 1;
                }
                if (ram_0607FB08 > ram_0607FB9C) ram_0607FB08 = ram_0607FB9C;
                all = 0;
            }
        }
        if (all) t->step++;
        break;
    case 2:
        all = 1;
        for (i = 0; i < t->count; i++) {
            if (t->slots[i]->how != 0) all = 0;
        }
        if (all) SCORE(3500)
        all = 1;
        for (i = 0; i < t->count; i++) {
            if (t->slots[i]->how != 1) all = 0;
        }
        if (all) SCORE(2500)
        all = 1;
        for (i = 0; i < t->count; i++) {
            if (t->slots[i]->how == 2 || t->slots[i]->how == 3) all = 0;
        }
        if (all) SCORE(1000)
        ((Course *)t->parent)->groups[t->number] = 0;
        t->routine = 0;
        break;
    }
}

/* the slots go round in what the pool has */
Slot *new_slot(void)
{
    Pool *p = ram_06049F20;
    Slot *s = p->next;

    s->is_counted = 0;
    s->is_over = 0;
    if (p->next + 1 < (Slot *)ram_0604BF20) ram_06049F20->next = ram_06049F20->next + 1;
    else ram_06049F20->next = (Slot *)((unsigned long)((char *)ram_06049F20 + 19) / 4 * 4);
    return s;
}

void drain_life(Course *t)
{
    Pool *p = ram_06049F20;

    ((volatile Course *)p->course)->way;
    t->drained += (p->speed >> 2) + 0x20ff;
    if (t->drained > 0x9000) {
        t->drained -= 0x9000;
        ram_0607FB08--;
    }
}

void change_speed(void)
{
    if (ram_06082358[0] & 0x2000 && !(ram_06082358[0] & 1)) {
        Pool *p = ram_06049F20;

        p->speed += 0x180;
        if (p->speed > 0x2000) ram_06049F20->speed = 0x2000;
    } else if (!(ram_06082358[0] & 0x2000) && ram_06082358[0] & 1) {
        Pool *p = ram_06049F20;

        p->speed -= 0x100;
        if (p->speed < 0x1000) ram_06049F20->speed = 0x1000;
    }
    ram_0607CF94 = ram_06049F20->speed;
}

void show_score(void)
{
    long n = (ram_06049F20->speed + 1023) >> 11;

    SCORE(n)
    text_base = 0xa000;
    text_x = 13;
    text_y = 2;
    print_060274F4(ram_0609AC14);
    text_base = 0xe000;
    text_x = 19;
    text_y = 2;
    print_060274F4(ram_0609AC1C, ram_06082940->a);
}

void show_pictures(int kind)
{
    switch (kind) {
    case 0:
        copy_later(ram_0609AC22, (void *)0x25c78000, 4160);
        break;
    case 1:
        copy_later(ram_0609CCA2, (void *)0x25c783c0, 240);
        copy_later(ram_0609CE82, (void *)0x25c781e0, 96);
        copy_later(ram_0609D9C2, (void *)0x25c78720, 16);
        break;
    case 2:
        copy_later(ram_0609CF42, (void *)0x25c78160, 320);
        copy_later(ram_0609D1C2, (void *)0x25c78520, 96);
        copy_later(ram_0609D9C2, (void *)0x25c78720, 16);
        break;
    case 3:
        copy_later(ram_0609D282, (void *)0x25c78600, 160);
        copy_later(ram_0609D3C2, (void *)0x25c782a0, 48);
    case 4:
        break;
    case 5:
        copy_later(ram_0609D422, (void *)0x25c782c0, 320);
        break;
    case 6:
        copy_later(ram_0609D6A2, (void *)0x25c78160, 192);
        copy_later(ram_0609D822, (void *)0x25c78560, 208);
        copy_later(ram_0609D9C2, (void *)0x25c78720, 16);
        break;
    }
}

long next_kind(Course *t)
{
    long kind = ram_0609D9E4[t->next_kind++];

    if (t->next_kind >= 19) t->next_kind = 0;
    return kind;
}

long next_count(Course *t)
{
    long count = ram_0609DA30[t->next_count++];

    if (t->next_count >= 13) t->next_count = 0;
    return count;
}

void next_form(Course *t, Group *g)
{
    long form, count;

    form = t->next_form++;
    if (t->next_form >= 9) t->next_form = 0;
    count = ram_0609DD58[t->next_size++];
    if (t->next_size >= 30) t->next_size = 0;
    g->form = form;
    g->count = count;
}

void place_start(long *to, int form, int number)
{
    long *p = ram_0609DA64[(short)form].of[(char)number].at;

    to[0] = p[0];
    to[1] = p[1];
    to[2] = p[2];
}

long next_target(Group *t)
{
    long i = t->next_target++;

    if (t->next_target >= 16) t->next_target = 0;
    i = (t->kind - 1) * 2 + ram_0609DDD0[i];
    return ram_0609DE10[i];
}

long next_way(Group *t)
{
    long way = ram_0609DE40[t->next_way++];

    if (t->next_way >= 38) t->next_way = 0;
    return way;
}

void start_06090CEC(Starter *t)
{
    long *at = ram_060A2480[t->kind][t->way];
    Start *s = &t->slot->start;
    Target *e = (Target *)add_06015C7C(t, s);

    begin_06090D8C(t, e);
    s->a = 0;
    s->b = 0;
    s->number = t->number;
    s->at = at;
    s->unknown_10 = 0;
    if (!ram_0609DF98[e->kind]->first) s->list = ram_0609DFF8;
    else s->list = ram_0609E018;
    t->routine = 0;
}

void begin_06090D8C(Starter *t, Target *e)
{
    Way *w = &ram_0607CF48;

    e->old_at[0] = w->at[0] + t->at[0];
    e->old_at[1] = w->at[1] + t->at[1];
    e->old_at[2] = w->at[2] + t->at[2];
    e->kind = t->kind;
    e->slot = t->slot;
}

void init_06090DC6(Target *t)
{
    ram_06082940->shown++;
    t->shape = ram_0609DF98[t->kind]->shape;
    t->can_be_shot = 1;
    t->body = new_body();
    t->body->place.group = 2;
    add_child(0, t->body);
    t->slot->is_over = 0;
}

#define DRAW_TARGET(shape_, now_) { \
    long *move; \
    long parts, places, depths; \
    Matrix *m; \
    void *shape = t->shape; \
    push_matrix(); \
    translate_top(t->old_at); \
    rotate_top_y(t->angle[1]); \
    rotate_top_x(t->angle[0]); \
    rotate_top_z(t->angle[2]); \
    m = top_matrix; \
    t->drawn_at[0] = (*m)[9]; \
    t->drawn_at[1] = (*m)[10]; \
    t->drawn_at[2] = (*m)[11]; \
    move = t->move; \
    parts = 0; \
    places = 0; \
    depths = t->depths; \
    draw_0602374C(shape_, &move, now_, &parts, &places, &depths); \
    pop_matrix(); }

void draw_06090E34(Target *t)
{
    DRAW_TARGET(shape, t->now)
}

void draw_06090EEC(Target *t)
{
    DRAW_TARGET(*((void **)shape + t->now), 0)
}

void lose_target(Target *t);
void burst_target(Target *t);

void step_06090FAC(Target *t)
{
    if (t->body->is_hit) {
        GO_ON(t, t->done = 3)
        switch (t->body->hit.group) {
        case 0:
            t->how = 2;
            break;
        case 1: {
            int c = t->body->hit.c;

            if (c <= 5) t->how = 1;
            else if (c <= 11) t->how = 0;
            break;
        }
        }
    }
    if (t->old_at[2] - ram_0607FB70[2] > 0x19000) lose_target(t);
}

void show_06091040(Target *t)
{
    add_to_layer(t->body, t->drawn_at);
    CAN_HIT(t, ram_0609DF98[t->kind]->how, ram_0609DF98[t->kind]->power)
    set_sphere(t->body, t->drawn_at, ram_0609DF98[t->kind]->radius);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->old_at, 0x176);
}

void lose_target(Target *t)
{
    t->routine = 0;
    free_body(t->body);
    t->slot->is_over = 1;
    t->slot->how = 3;
}

void end_0609113A(Target *t)
{
    ram_06082940->gone++;
    t->routine = 0;
    free_body(t->body);
    t->slot->is_over = 1;
    t->slot->how = t->how;
    if (t->how != 2) burst_target(t);
}

void burst_target(Target *t)
{
    Motion *f = (Motion *)t->old_at;
    Puff *p, *q;

    switch (ram_0609DF98[t->kind]->burst) {
    case 0:
        p = (Puff *)add_task(t, step_0609036C);
        COPY(p->at, f->at)
        break;
    case 1:
        q = (Puff *)add_task(t, step_0601B678);
        p = (Puff *)add_task(t, break_0601B748);
        COPY(q->at, f->at)
        COPY(p->at, f->at)
        break;
    case 2:
        p = (Puff *)add_task(t, step_06090410);
        COPY(p->at, f->at)
        COPY(p->speed, f->speed)
        break;
    }
}
