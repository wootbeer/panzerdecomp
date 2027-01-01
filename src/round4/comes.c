/* 06090650: the boss of the fourth episode: it comes, goes round the dragon, and then does one of four things after the other (act) */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
typedef struct { long at[3], speed[3]; } Flying;
typedef struct { void (*routine)(Jointed *t); long at[3]; short angle[3], unknown_16; } Act;
typedef struct { char unknown_00[8]; long a, b; } Total;
extern Total ram_06082930;
extern Act ram_060B2410[6];
extern long ram_002891BC[], ram_00289504[], ram_0028984C[];    /* where it turns, frame for frame */
extern short ram_00289D38[], ram_00289B94[];
extern short ram_0607FB08;              /* the dragon's life */
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void init_06096E2A(Jointed *t), init_06096CA8(Jointed *t), start_06097964(Jointed *t);
void draw_060991E4(Jointed *t, short frame), draw_0609A524(Jointed *t, short frame), draw_06099860(Jointed *t, short frame), draw_06099DDC(Jointed *t, short frame),
    draw_06098E9C(Jointed *t, short frame);
void come_060906C0(Jointed *t), pass_06090782(Jointed *t), choose_06090B62(Jointed *t);

void begin_06090650(Jointed *t)
{
    switch (t->step) {
    case 0:
        init_06096E2A(t);
        init_06096CA8(t);
        start_06097964(t);
        ram_06082940->shown++;
        t->step++;
    case 1:
        PLAY(13, 127)
        t->routine = come_060906C0;
        t->step = 0;
        break;
    }
}

/* it stands until the dragon is near, and then opens */
void come_060906C0(Jointed *t)
{
    long *at = t->at;

    switch (t->step) {
    case 0:
        push_matrix();
        translate_top(at);
        rotate_top_y(0x400);
        draw_060991E4(t, t->frame);
        pop_matrix();
        if (ram_0607FB70[0] >= at[0] - 0x2800) t->step++;
        break;
    case 1:
        push_matrix();
        translate_top(at);
        rotate_top_y(0x400);
        draw_060991E4(t, t->frame);
        pop_matrix();
        if (++t->frame >= 110) {
            t->frame = 0;
            t->routine = pass_06090782;
            t->step = 0;
        }
        break;
    }
}

#define STOP(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}
/* past the dragon, round behind it, and there it turns to it */
void pass_06090782(Jointed *t)
{
    Flying *w = (Flying *)t->at;

    switch (t->step) {
    case 0:
        t->time = 0;
        w->at[0] += 0x3280;
        w->at[1] += 0x14c0;
        w->speed[0] = 0x1c0;
        w->speed[1] = 0;
        w->speed[2] = 0;
        t->step++;
    case 1:
        w->at[0] += w->speed[0];
        w->at[1] += w->speed[1];
        w->at[2] += w->speed[2];
        if (0x300 - w->speed[0] < 12) w->speed[0] = 0x300;
        else w->speed[0] += 12;
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        draw_0609A524(t, t->frame);
        pop_matrix();
        if (++t->frame >= 67) t->frame = 0;
        if (w->at[0] >= 0x80400) {
            PLAY(14, 127)
            t->frame = 0;
            t->step++;
        }
        break;
    case 2:
        w->at[0] += w->speed[0];
        w->at[1] += w->speed[1];
        w->at[2] += w->speed[2];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        draw_06099860(t, t->frame);
        pop_matrix();
        if (++t->frame >= 80) t->frame = 79;
        if (w->at[0] >= 0x83400) t->step++;
        break;
    case 3:
        t->unknown_68 = 0;
        t->angle[0] = 0;
        w->at[0] = 0x83400;
        w->at[2] = -0x145000;
        t->away[1] = w->at[1] - ram_0607FB70[1];
        t->time = 60;
        w->speed[1] = (-0x6400 - t->away[1]) / 60;
        t->step++;
    case 4:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        t->away[1] += w->speed[1];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        draw_06099860(t, t->frame);
        pop_matrix();
        if (++t->frame >= 80) t->frame = 79;
        if (--t->time <= 0) {
            t->away[1] = 0;
            t->frame = 0;
            t->step++;
        }
        break;
    case 5:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        translate_top_x(ram_002891BC[t->frame]);
        translate_top_y(ram_00289504[t->frame]);
        translate_top_z(ram_0028984C[t->frame]);
        rotate_top_y(ram_00289D38[t->frame]);
        rotate_top_x(ram_00289B94[t->frame]);
        draw_06099DDC(t, t->frame);
        pop_matrix();
        if (++t->frame >= 210) {
            t->frame = 0;
            t->is_h = 0;
            t->is_closed = 0;
            STOP(13)
            ram_06082930.b = 100;
            ram_06082930.a = 100;
            t->routine = choose_06090B62;
            t->step = 0;
        }
        break;
    }
}

/* between two of the four: with the dragon down, nothing of it can be shot any more */
void choose_06090B62(Jointed *t)
{
    Flying *w = (Flying *)t->at;
    int i;

    switch (t->step) {
    case 0:
        t->time = 0;
        w->at[0] = 0x83400;
        w->at[2] = -0x145000;
        t->away[1] = 0;
        t->step++;
    case 1:
        w->at[1] = t->away[1] + ram_0607FB70[1];
        push_matrix();
        translate_top(t->at);
        rotate_top_y(0x400);
        translate_top_x(ram_060B2410[t->act].at[0]);
        translate_top_y(ram_060B2410[t->act].at[1]);
        translate_top_z(ram_060B2410[t->act].at[2]);
        rotate_top_z(ram_060B2410[t->act].angle[2]);
        rotate_top_y(ram_060B2410[t->act].angle[1]);
        rotate_top_x(ram_060B2410[t->act].angle[0]);
        draw_06098E9C(t, t->frame);
        pop_matrix();
        t->routine = ram_060B2410[t->act].routine;
        t->step = 0;
        if (++t->act >= 6U) t->act = 0;
        break;
    default:
        break;
    }
    if (ram_0607FB08 < 0) {
        i = 0;
        do t->can_be_shot[i] |= 2;
        while (++i < 7);
    }
}
