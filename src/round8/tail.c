/* 06090E54: one of four that are carried along, let go and fly at the dragon with a tail of seven lights */
#include "collide.h"
#include "task.h"
#include "enemy.h"
typedef struct { ENEMY_AT char unknown_14e[2]; Matrix matrix; } Sender;
typedef struct {
    TASK
    Sender *parent;
    short which, unknown_16;            /* 14: of four */
    long at[3], speed[3], fast;         /* 18 */
    char unknown_34[28];
    long shown[3];                      /* 50: while it's carried */
    short place[3], unknown_62;         /* 5C: on the one that carries it */
    long line[2][3];                    /* 64: what can hit */
    struct { short now; long at[3]; } tail[8];         /* 7C: where it was */
    unsigned short now;                 /* FC */
    short unknown_fe, wait;
    Body body;                          /* 104 */
} Tail;
typedef struct { short xa, ya, width, height; unsigned short picture; } Shape;
extern unsigned short ram_060B0F28[20], ram_060B0F50[20];       /* pictures and how they are drawn, one after the other */
extern long ram_060B0F78[7][2], ram_060B0FB0[7][2];     /* how large each light is, and where its corner is */
extern short ram_060B0FE8[7], ram_060B0FF6[4], ram_060B0FFE[4][3], ram_060B1016[4][3];
extern long ram_0607FD10[];
void aim_06015100(long *from, long *to, long *by);
void draw_0601D34A(long *place, Shape *s, unsigned short control, unsigned short mode, short colour, void *shades);
void draw_0601D788(Shape *s, unsigned short control, unsigned short mode, short colour, void *shades);
void push_this_matrix(Matrix *m);
void transform_0601F2BC(long *v, long *to, long *m);
void translate_top_short(short *at);
void draw_06091118(Tail *t), draw_0609119C(Tail *t);

void step_06090E54(Tail *t)
{
    long *at = t->at;
    int i;

    switch (t->step) {
    case 0:
        t->wait = ram_060B0FF6[t->which];
        t->step++;
    case 1:
        if (--t->wait > 0) break;
        t->step++;
        break;
    case 2:
        t->place[0] = ram_060B0FFE[t->which][0];
        t->place[1] = ram_060B0FFE[t->which][1];
        t->place[2] = ram_060B0FFE[t->which][2];
        t->now = 0;
        t->wait = 20;
        t->body.place.group = 4;
        add_child((Body *)0, &t->body);
        t->step++;
    case 3:
        if (t->parent->routine == 0) t->routine = 0;
        if (--t->wait <= 0) t->step++;
        t->place[0] += ram_060B1016[t->which][0];
        t->place[1] += ram_060B1016[t->which][1];
        t->place[2] += ram_060B1016[t->which][2];
        push_this_matrix(&t->parent->matrix);
        translate_top_short(t->place);
        {
            Matrix *m = top_matrix;

            t->shown[0] = (*m)[9];
            t->shown[1] = (*m)[10];
            t->shown[2] = (*m)[11];
        }
        transform_0601F224(t->shown, at, ram_0607FD10);
        draw_06091118(t);
        pop_matrix();
        break;
    case 4:
        at[6] = 0xf00;
        aim_06015100(at, ram_0607FB70, ram_0607FB7C);
        for (i = 0; i < 7; i++) {
            t->tail[i].now = t->now;
            t->tail[i].at[0] = at[0];
            t->tail[i].at[1] = at[1];
            t->tail[i].at[2] = at[2];
        }
        t->wait = 400;
        t->step++;
    case 5:
        if (--t->wait <= 0) t->step = 6;
        if (at[1] <= 0) t->step = 6;
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        draw_0609119C(t);
        break;
    case 6:
        t->routine = 0;
        break;
    }
}

/* the light alone */
void draw_06091118(Tail *t)
{
    Shape s;

    s.xa = ram_060B0FB0[0][0];
    s.ya = ram_060B0FB0[0][1];
    s.width = ram_060B0F78[0][0];
    s.height = ram_060B0F78[0][1];
    s.picture = ram_060B0F28[t->now];
    draw_0601D34A(t->shown, &s, ((unsigned short *)ram_060B0F50)[t->now], 136, ram_060B0FE8[0], (void *)0);
    if (++t->now >= 20) t->now = 0;
}

/* with its tail */
void draw_0609119C(Tail *t)
{
    Shape s;
    Motion *f = (Motion *)t->at;
    Matrix *m;
    int i;

    for (i = 6; i > 0; i--) {
        t->tail[i].now = t->tail[i - 1].now;
        t->tail[i].at[0] = t->tail[i - 1].at[0];
        t->tail[i].at[1] = t->tail[i - 1].at[1];
        t->tail[i].at[2] = t->tail[i - 1].at[2];
    }
    t->tail[0].now = t->now;
    t->tail[0].at[0] = f->at[0];
    t->tail[0].at[1] = f->at[1];
    t->tail[0].at[2] = f->at[2];
    m = top_matrix;
    transform_0601F2BC(t->tail[0].at, t->line[0], (long *)m);
    transform_0601F2BC(t->tail[1].at, t->line[1], (long *)m);
    add_to_layer(&t->body, t->line[0]);
    HARMS(&t->body, 2, 15, t->speed)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_line(&t->body, t->line[1], t->line[0]);
    for (i = 0; i < 7; i++) {
        push_matrix();
        translate_top(t->tail[i].at);
        s.xa = ram_060B0FB0[i][0];
        s.ya = ram_060B0FB0[i][1];
        s.width = ram_060B0F78[i][0];
        s.height = ram_060B0F78[i][1];
        s.picture = ram_060B0F28[t->tail[i].now];
        draw_0601D788(&s, ram_060B0F50[t->tail[i].now], 136, ram_060B0FE8[i], (void *)0);
        pop_matrix();
    }
    if (++t->now >= 20) t->now = 0;
}
