/* 0609E478: a thing of three parts one behind the other, and its two sides of five each; what is shot off is shown in one colour */
#include "task.h"
#include "drawing.h"
typedef struct {
    char unknown_00[100];
    unsigned unknown_64 : 13, lost_tail : 1, lost_side : 1, lost_other : 1, unknown_66 : 16;    /* 64 */
    char unknown_68[20];
    long seen_at[3];                    /* 7C: to the eye */
    char unknown_88[171];
    char side_a, side_b;                /* 133: which picture of each */
    char unknown_135[3];
    short colour;
} Jointed;
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_zyx(short *angles);
void share_06023388(void *shape);
void share_06023526(void *shape, unsigned short colour);
#define PART(lost, shapes, n, lit) \
    if (!(t->lost)) share_06023388(((void **)shapes)[n]); \
    else share_06023526((void *)lit, t->colour);
/* each is moved from the one before */
#define NEXT(at) \
    translate_top_y(((long *)at)[1]); \
    translate_top_z(((long *)at)[2]);
void step_06098128(void *t);
void side_06097EAC(Jointed *t), other_06098054(Jointed *t);
extern short ram_060B2AFC[3], ram_060B2B02[3];
void tail_0609F0A6(Jointed *t), tail_0609F108(Jointed *t), tail_0609F144(Jointed *t);
void side_0609F1B0(Jointed *t), side_0609F1F2(Jointed *t), side_0609F25C(Jointed *t), side_0609F296(Jointed *t), side_0609F308(Jointed *t);
void other_0609F34A(Jointed *t), other_0609F3C8(Jointed *t), other_0609F402(Jointed *t), other_0609F464(Jointed *t), other_0609F4A6(Jointed *t);

typedef struct { char task[20]; long at[3]; } Puff;
typedef struct { short what; char side, volume; } Sound;
typedef long Matrix[12];
extern Sound sounds[32];
extern short last_sound;
extern Matrix *top_matrix;
extern long ram_0607FD10[];
void transform_0601F224(long *v, long *to, long *m);
void step_06097352(Puff *t), step_06097410(Puff *t);
void piece_0609F540(Jointed *t), piece_0609F56C(Jointed *t);
#define PLAY(n, loud) if (1) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
#define HERE { \
    Matrix *m = top_matrix; \
    at[0] = (*m)[9]; \
    at[1] = (*m)[10]; \
    at[2] = (*m)[11]; }
/* frame for frame */
#define FLIES(x, y, z, c, b, a) \
    translate_top_x(((long *)x)[frame]); \
    translate_top_y(((long *)y)[frame]); \
    translate_top_z(((long *)z)[frame]); \
    rotate_top_z(((short *)c)[frame]); \
    rotate_top_y(((short *)b)[frame]); \
    rotate_top_x(((short *)a)[frame]);
#define PUFF_HERE(n, routine) { \
    PLAY(n, 127) \
    p = (Puff *)add_task(t, routine); \
    transform_0601F224(at, p->at, ram_0607FD10); \
}
/* one part is off, from one frame to another */
#define OFF(first, last, x, y, z, c, b, a, shape) \
    if (frame >= first && frame <= last) { \
        push_matrix(); \
        FLIES(x, y, z, c, b, a) \
        share_06023388((void *)shape); \
        HERE \
        if (frame == first) PUFF_HERE(20, step_06097352) \
        else if (frame == last) PUFF_HERE(23, step_06097410) \
        pop_matrix(); \
    }
/* it falls apart: one part after the other comes off, and where it does and where it ends something goes off */
void break_0609E478(Jointed *t, short frame)
{
    long at[3];
    Puff *p;

    push_matrix();
    if (frame < 174) {
        translate_top_y(0x3200);
        rotate_top_z(((short *)0x2a96e8)[frame]);
        rotate_top_y(((short *)0x2a942a)[frame]);
        rotate_top_x(((short *)0x2a916c)[frame]);
        share_06023388((void *)0x29902c);
        HERE
        transform_0601F224(at, t->seen_at, ram_0607FD10);
    }
    if (frame < 68) {
        push_matrix();
        translate_top_y(*(long *)0x299440);
        translate_top_z(*(long *)0x299444);
        rotate_top_z(((short *)0x2b1a92)[frame]);
        rotate_top_y(((short *)0x2b17d4)[frame]);
        rotate_top_x(((short *)0x2b1516)[frame]);
        share_06023388((void *)0x29913c);
        pop_matrix();
    }
    if (frame < 127) {
        push_matrix();
        piece_0609F540(t);
        pop_matrix();
    }
    if (frame < 159) {
        push_matrix();
        translate_top((long *)0x2993e4);
        share_06023388((void *)0x29911c);
        pop_matrix();
    }
    if (frame < 89) {
        push_matrix();
        piece_0609F56C(t);
        pop_matrix();
    }
    pop_matrix();
    if (frame >= 174) {
        push_matrix();
        FLIES(0x2ae3b8, 0x2ae934, 0x2aeeb0, 0x2af9a8, 0x2af6ea, 0x2af42c)
        HERE
        transform_0601F224(at, t->seen_at, ram_0607FD10);
        if (frame <= 349) {
            share_06023388((void *)0x29df30);
            if (frame == 174) PUFF_HERE(20, step_06097352)
            else if (frame == 349) PUFF_HERE(23, step_06097410)
        }
        pop_matrix();
    }
    OFF(68, 279, 0x2afc68, 0x2b01e4, 0x2b0760, 0x2b1258, 0x2b0f9a, 0x2b0cdc, 0x29e620)
    OFF(127, 294, 0x2a99a8, 0x2a9f24, 0x2aa4a0, 0x2aaf98, 0x2aacda, 0x2aaa1c, 0x29ec60)
    OFF(159, 329, 0x2acb08, 0x2ad084, 0x2ad600, 0x2ae0f8, 0x2ade3a, 0x2adb7c, 0x29ede4)
    OFF(89, 339, 0x2ab258, 0x2ab7d4, 0x2abd50, 0x2ac848, 0x2ac58a, 0x2ac2cc, 0x29ef68)
}

void swing_0609ED50(Jointed *t)
{
    long unused[3];

    step_06098128(t);
    push_matrix();
    rotate_top_zyx(ram_060B2AFC);
    side_06097EAC(t);
    share_06023388(((void **)0x2b1f88)[t->side_a]);
    push_matrix();
    translate_top((long *)0x299258);
    rotate_top_y(*(short *)0x2a228a);
    share_06023388(((void **)0x2b1f98)[t->side_a]);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299284);
    rotate_top_z(*(short *)0x2a226c);
    rotate_top_y(*(short *)0x2a224e);
    rotate_top_x(*(short *)0x299290);
    share_06023388(((void **)0x2b1fa8)[t->side_a]);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992b0);
    rotate_top_z(*(short *)0x2a22c6);
    rotate_top_y(*(short *)0x2a22a8);
    rotate_top_x(*(short *)0x2992bc);
    share_06023388(((void **)0x2b1fb8)[t->side_a]);
    pop_matrix();
    pop_matrix();
}

void swing_0609EE94(Jointed *t)
{
    long unused[3];

    step_06098128(t);
    push_matrix();
    rotate_top_zyx(ram_060B2B02);
    share_06023388(((void **)0x2b1fd8)[t->side_b]);
    other_06098054(t);
    push_matrix();
    translate_top((long *)0x299334);
    rotate_top_y(*(short *)0x2a25de);
    share_06023388(((void **)0x2b1fe8)[t->side_b]);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299360);
    rotate_top_z(*(short *)0x2a25c0);
    rotate_top_y(*(short *)0x2a25a2);
    rotate_top_x(*(short *)0x29936c);
    share_06023388(((void **)0x2b1ff8)[t->side_b]);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x29938c);
    rotate_top_z(*(short *)0x2a261a);
    rotate_top_y(*(short *)0x2a25fc);
    rotate_top_x(*(short *)0x299398);
    share_06023388(((void **)0x2b2008)[t->side_b]);
    pop_matrix();
    pop_matrix();
}

void draw_0609EFD8(Jointed *t)
{
    tail_0609F0A6(t);
    push_matrix();
    tail_0609F108(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
}

void draw_0609F002(Jointed *t)
{
    side_0609F1B0(t);
    push_matrix();
    side_0609F1F2(t);
    push_matrix();
    side_0609F25C(t);
    pop_matrix();
    push_matrix();
    side_0609F296(t);
    pop_matrix();
    push_matrix();
    side_0609F308(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609F054(Jointed *t)
{
    other_0609F34A(t);
    push_matrix();
    other_0609F3C8(t);
    push_matrix();
    other_0609F402(t);
    pop_matrix();
    push_matrix();
    other_0609F464(t);
    pop_matrix();
    push_matrix();
    other_0609F4A6(t);
    pop_matrix();
    pop_matrix();
}

void tail_0609F0A6(Jointed *t)
{
    NEXT(0x29917c)
    if (!(t->lost_tail)) share_06023388((void *)0x29903c);
    else share_06023526((void *)0x29903c, t->colour);
}

void tail_0609F108(Jointed *t)
{
    NEXT(0x2991a8)
    if (!(t->lost_tail)) share_06023388((void *)0x29904c);
    else share_06023526((void *)0x29904c, t->colour);
}

void tail_0609F144(Jointed *t)
{
    NEXT(0x2991d4)
    if (!(t->lost_tail)) share_06023388((void *)0x29905c);
    else share_06023526((void *)0x29905c, t->colour);
}

void side_0609F1B0(Jointed *t)
{
    translate_top((long *)0x299200);
    rotate_top_zyx((short *)0x29920c);
    PART(lost_side, 0x2b1f78, t->side_a, 0x29906c)
}

void side_0609F1F2(Jointed *t)
{
    translate_top((long *)0x29922c);
    PART(lost_side, 0x2b1f88, t->side_a, 0x29907c)
}

void side_0609F25C(Jointed *t)
{
    translate_top((long *)0x299258);
    PART(lost_side, 0x2b1f98, t->side_a, 0x29908c)
}

void side_0609F296(Jointed *t)
{
    translate_top((long *)0x299284);
    rotate_top_x(*(short *)0x299290);
    PART(lost_side, 0x2b1fa8, t->side_a, 0x29909c)
}

void side_0609F308(Jointed *t)
{
    translate_top((long *)0x2992b0);
    rotate_top_x(*(short *)0x2992bc);
    PART(lost_side, 0x2b1fb8, t->side_a, 0x2990ac)
}

void other_0609F34A(Jointed *t)
{
    translate_top((long *)0x2992dc);
    rotate_top_zyx((short *)0x2992e8);
    PART(lost_other, 0x2b1fc8, t->side_b, 0x2990bc)
}

void other_0609F3C8(Jointed *t)
{
    translate_top((long *)0x299308);
    PART(lost_other, 0x2b1fd8, t->side_b, 0x2990cc)
}

void other_0609F402(Jointed *t)
{
    translate_top((long *)0x299334);
    PART(lost_other, 0x2b1fe8, t->side_b, 0x2990dc)
}

void other_0609F464(Jointed *t)
{
    translate_top((long *)0x299360);
    rotate_top_x(*(short *)0x29936c);
    PART(lost_other, 0x2b1ff8, t->side_b, 0x2990ec)
}

void other_0609F4A6(Jointed *t)
{
    translate_top((long *)0x29938c);
    rotate_top_x(*(short *)0x299398);
    PART(lost_other, 0x2b2008, t->side_b, 0x2990fc)
}

typedef struct { long size, at[3]; short angle[3]; } Joint;
void piece_0609F51C(Jointed *t)
{
    Joint *j = (Joint *)0x299438;

    translate_top_y(j->at[1]);
    translate_top_z(j->at[2]);
    rotate_top_x(j->angle[0]);
    share_06023388((void *)0x29913c);
}

void piece_0609F540(Jointed *t)
{
    translate_top_y(((Joint *)0x2993b4)->at[1]);
    translate_top_z(((Joint *)0x2993b4)->at[2]);
    share_06023388((void *)0x29910c);
}

void piece_0609F55A(Jointed *t)
{
    translate_top((long *)0x2993e4);
    share_06023388((void *)0x29911c);
}

void piece_0609F56C(Jointed *t)
{
    Joint *j = (Joint *)0x29940c;

    translate_top(j->at);
    rotate_top_z(j->angle[2]);
    rotate_top_x(j->angle[0]);
    share_06023388((void *)0x29912c);
}
