/* 0609ED50: a thing of three parts one behind the other, and its two sides of five each; what is shot off is shown in one colour */
#include "task.h"
#include "drawing.h"
typedef struct {
    char unknown_00[100];
    unsigned unknown_64 : 13, lost_tail : 1, lost_side : 1, lost_other : 1, unknown_66 : 16;    /* 64 */
    char unknown_68[203];
    char side_a, side_b;                /* 133: which picture of each */
    char unknown_135[3];
    short colour;
} Jointed;
void push_matrix(void);
void pop_matrix(void);
void translate_top(long *v);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(int a);
void rotate_top_y(int a);
void rotate_top_z(int a);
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
void piece_0609F51C(void)
{
    Joint *j = (Joint *)0x299438;

    translate_top_y(j->at[1]);
    translate_top_z(j->at[2]);
    rotate_top_x(j->angle[0]);
    share_06023388((void *)0x29913c);
}

void piece_0609F540(void)
{
    translate_top_y(((Joint *)0x2993b4)->at[1]);
    translate_top_z(((Joint *)0x2993b4)->at[2]);
    share_06023388((void *)0x29910c);
}

void piece_0609F55A(void)
{
    translate_top((long *)0x2993e4);
    share_06023388((void *)0x29911c);
}

void piece_0609F56C(void)
{
    Joint *j = (Joint *)0x29940c;

    translate_top(j->at);
    rotate_top_z(j->angle[2]);
    rotate_top_x(j->angle[0]);
    share_06023388((void *)0x29912c);
}
