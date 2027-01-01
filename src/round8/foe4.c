/* 060959E4: one that lets out others, and has a body of the 128 */
#include "foe.h"
extern char ram_060B3868[];
extern long ram_060B85FC[];
extern long ram_060B860A[];
extern long ram_060B8618[7][3];
extern void *ram_060B866C[7];

void init_060959E4(Walker *t)
{
    int n;

    t->shape = (void *)0x288c8c;
    t->move = 0;
    t->unknown_144 = 0;
    t->now = 0;
    t->depths = (long)ram_060B85FC;
    t->life = 5;
    t->can_be_shot = 1;
    t->body = new_body();
    t->own[0] = 0;
    t->own[1] = 0;
    ram_06082940->shown++;
    t->body->place.group = 2;
    n = add_child(0, t->body);
}

void step_06095A4C(Walker *t)
{
    WAIT
}

void step_06095AA4(Walker *t)
{
    add_to_layer(t->body, t->drawn_at);
    HARMS(t->body, 4, 30, t->speed)
    t->body->is_hit = 0;
    t->body->tests = 1;
    set_sphere(t->body, t->drawn_at, 1536);
    add_target(t, t->drawn_at, &t->can_be_shot, 0, t->drawn_at);
    show_on_radar(t->at, 374);
}

void hit_06095B58(Walker *t)
{
    LESS_LIFE((*t->body), ram_060B85FC, ram_060B860A)
}

/* far away, a simpler one */
void draw_06095C18(Walker *t)
{
    short a[3];
    Matrix *m;

    TURNED(a)
    if (t->drawn_at[2] <= 0x6400) DRAW(0x288c8c, t->move, t->now)
    else DRAW(0x288fc0, 0, 0)
    pop_matrix();
}

void break_06095D38(Walker *t)
{
    Puff *p;

    PIECES(ram_060B8618, ram_060B866C, t->body->hit.at, 768)
    PUFF(Puff, p, step_060914BA)
    free_body(t->body);
    PLAY(14, 127)
    ram_06082940->gone++;
    t->routine = 0;
}

int end_06095E8C(Walker *t)
{
    free_body(t->body);
    t->routine = 0;
}

int is_down_06095EA6(Walker *t)
{
    if (t->at[1] <= 0) return 1;
    return 0;
}

/* turned to the dragon */
void turn_06095EC0(Walker *t)
{
    TURN_TO_DRAGON(t->angle[1])
}

typedef struct { TASK Task *parent; long unknown_14, which; } Part;
void parts_06095F08(Walker *t)
{
    Part *p;
    int i = 0;

    p = (Part *)add_task(t, step_060907EC);
    p->which = i;
    i++;
    p = (Part *)add_task(t, step_060907EC);
    p->which = i;
    i++;
    p = (Part *)add_task(t, step_060907EC);
    p->which = i;
    PLAY(21, 127)
}

void shoot_06095F8C(Walker *t)
{
    Shot *p = (Shot *)add_task(t, step_0601B890);

    p->flight.at[0] = t->at[0];
    p->flight.at[1] = t->at[1];
    p->flight.at[2] = t->at[2];
    p->speed = 0x280;
    p->kind = ram_060B3868;
    PLAY(20, 127)
}

void splash_06095FE4(Walker *t)
{
    Puff *p;

    PUFF(Puff, p, step_0609143C)
    PLAY(17, 127)
}

void nothing_06096050(Walker *t)
{
}
