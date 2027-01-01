/* 06098E9C: the boss is drawn part by part, and while each part's matrix is on top, what hits it and where it can be aimed at are worked out */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
extern long ram_0607FD10[];
void transform_0601F224(long *v, long *to, long *m);
void show_on_radar(long *at, int picture);
void hit_06098128(Jointed *t);
void touch_06097AB0(Jointed *t), touch_06097B34(Jointed *t), touch_06097BFC(Jointed *t), touch_06097D10(Jointed *t), touch_06097DD8(Jointed *t),
    touch_06097EAC(Jointed *t), touch_06097F80(Jointed *t), touch_06098054(Jointed *t);
void aim_06098B18(Jointed *t), aim_06098B78(Jointed *t), aim_06098BEA(Jointed *t), aim_06098C80(Jointed *t), aim_06098CFA(Jointed *t),
    aim_06098D90(Jointed *t), aim_06098E2C(Jointed *t);
void tail_0609F0A6(Jointed *t), tail_0609F108(Jointed *t), tail_0609F144(Jointed *t);
void side_0609F1B0(Jointed *t), side_0609F1F2(Jointed *t), side_0609F25C(Jointed *t), side_0609F296(Jointed *t), side_0609F308(Jointed *t);
void other_0609F34A(Jointed *t), other_0609F3C8(Jointed *t), other_0609F402(Jointed *t), other_0609F464(Jointed *t), other_0609F4A6(Jointed *t);
void head_0609F51C(Jointed *t), head_0609F540(Jointed *t), head_0609F56C(Jointed *t);
#define SEEN(to) { \
    Matrix *m = top_matrix; \
    at[0] = (*m)[9]; \
    at[1] = (*m)[10]; \
    at[2] = (*m)[11]; \
    transform_0601F224(at, to, ram_0607FD10); \
}
#define PART(draw) \
    push_matrix(); \
    draw(t); \
    pop_matrix();

void draw_06098E9C(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    share_06023388((void *)0x29902c);
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        tail_0609F0A6(t);
        SEEN(t->seen_tail)
        push_matrix();
        tail_0609F108(t);
        touch_06097D10(t);
        aim_06098B78(t);
        SEEN(t->places[0])
        pop_matrix();
        PART(tail_0609F144)
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        side_0609F1B0(t);
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        side_0609F1F2(t);
        touch_06097EAC(t);
        aim_06098C80(t);
        PART(side_0609F25C)
        PART(side_0609F296)
        PART(side_0609F308)
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        other_0609F34A(t);
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        other_0609F3C8(t);
        touch_06098054(t);
        aim_06098D90(t);
        PART(other_0609F402)
        PART(other_0609F464)
        PART(other_0609F4A6)
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    head_0609F51C(t);
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    PART(head_0609F540)
    push_matrix();
    translate_top((long *)0x2993e4);
    share_06023388((void *)0x29911c);
    pop_matrix();
    PART(head_0609F56C)
    pop_matrix();
}

/* frame for frame from the tables of one movement; what was shot off is shown in one colour */
#define XL(table) ((long *)table)[frame]
#define XW(table) ((short *)table)[frame]
#define L(a) *(long *)a
#define W(a) *(short *)a
#define SHARE(shape) share_06023388((void *)shape);
#define TAIL(shape) \
    if (!t->lost_tail) share_06023388((void *)shape); \
    else share_06023526((void *)shape, t->colour);
#define SIDE(shapes, bare) \
    if (!t->lost_side) share_06023388(((void **)shapes)[t->side_a]); \
    else share_06023526((void *)bare, t->colour);
#define OTHER(shapes, bare) \
    if (!t->lost_other) share_06023388(((void **)shapes)[t->side_b]); \
    else share_06023526((void *)bare, t->colour);
void share_06023526(void *shape, unsigned short colour);
void translate_top_x(long x);
void transform_0601F2BC(long *v, long *to, Matrix *m);
extern long ram_060B2ACC[3], ram_060B2AD8[3], ram_060B2AE4[3], ram_060B2AF0[3];
#define AIM_FOR(place, to, m) \
    transform_0601F2BC(place, at, m); \
    transform_0601F224(at, t->to, ram_0607FD10);
void translate_top_y(long y);
void translate_top_z(long z);

void draw_060991E4(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    translate_top_x(XL(0x29efa4));
    translate_top_y(XL(0x29f15c));
    translate_top_z(XL(0x29f314));
    rotate_top_z(XW(0x29f684));
    rotate_top_y(XW(0x29f5a8));
    rotate_top_x(XW(0x29f4cc));
    SHARE(0x29902c)
    touch_06097B34(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    push_matrix();
    translate_top_y(L(0x299180));
    translate_top_z(L(0x299184));
    rotate_top_y(XW(0x2a0520));
    rotate_top_x(XW(0x2a0444));
    TAIL(0x29903c)
    push_matrix();
    translate_top_y(L(0x2991ac));
    translate_top_z(L(0x2991b0));
    rotate_top_x(XW(0x2a05fc));
    TAIL(0x29904c)
    touch_06097D10(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299200);
    rotate_top_z(XW(0x29fe40));
    rotate_top_y(XW(0x29fd64));
    rotate_top_x(XW(0x29fc88));
    SIDE(0x2b1f78, 0x29906c)
    touch_06097DD8(t);
    push_matrix();
    side_0609F1F2(t);
    touch_06097EAC(t);
    push_matrix();
    translate_top((long *)0x299258);
    rotate_top_y(XW(0x2a096c));
    rotate_top_x(XW(0x2a0890));
    SIDE(0x2b1f98, 0x29908c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299284);
    rotate_top_y(XW(0x2a07b4));
    rotate_top_x(XW(0x2a06d8));
    SIDE(0x2b1fa8, 0x29909c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992b0);
    rotate_top_y(XW(0x2a0b24));
    rotate_top_x(XW(0x2a0a48));
    SIDE(0x2b1fb8, 0x2990ac)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992dc);
    rotate_top_z(XW(0x29fbac));
    rotate_top_y(XW(0x29fad0));
    rotate_top_x(XW(0x29f9f4));
    OTHER(0x2b1fc8, 0x2990bc)
    touch_06097F80(t);
    push_matrix();
    other_0609F3C8(t);
    touch_06098054(t);
    push_matrix();
    translate_top((long *)0x299334);
    rotate_top_y(XW(0x2a01b0));
    rotate_top_x(XW(0x2a00d4));
    OTHER(0x2b1fe8, 0x2990dc)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299360);
    rotate_top_y(XW(0x29fff8));
    rotate_top_x(XW(0x29ff1c));
    OTHER(0x2b1ff8, 0x2990ec)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x29938c);
    rotate_top_y(XW(0x2a0368));
    rotate_top_x(XW(0x2a028c));
    OTHER(0x2b2008, 0x2990fc)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x29f918));
    rotate_top_y(XW(0x29f83c));
    rotate_top_x(XW(0x29f760));
    SHARE(0x29913c)
    touch_06097BFC(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_06099860(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    translate_top_y(XL(0x2a829c));
    rotate_top_z(XW(0x2a851c));
    rotate_top_y(XW(0x2a847c));
    rotate_top_x(XW(0x2a83dc));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    push_matrix();
    translate_top_y(L(0x299180));
    translate_top_z(L(0x299184));
    rotate_top_x(XW(0x2a8abc));
    TAIL(0x29903c)
    push_matrix();
    translate_top_y(L(0x2991ac));
    translate_top_z(L(0x2991b0));
    rotate_top_x(XW(0x2a8b5c));
    TAIL(0x29904c)
    touch_06097D10(t);
    aim_06098B78(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299200);
    rotate_top_z(XW(0x2a8a1c));
    rotate_top_y(XW(0x2a897c));
    rotate_top_x(XW(0x2a88dc));
    SIDE(0x2b1f78, 0x29906c)
    touch_06097DD8(t);
    aim_06098BEA(t);
    push_matrix();
    side_0609F1F2(t);
    touch_06097EAC(t);
    aim_06098C80(t);
    push_matrix();
    translate_top((long *)0x299258);
    rotate_top_y(XW(0x2a8ddc));
    rotate_top_x(XW(0x2a8d3c));
    SIDE(0x2b1f98, 0x29908c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299284);
    rotate_top_y(XW(0x2a8c9c));
    rotate_top_x(XW(0x2a8bfc));
    SIDE(0x2b1fa8, 0x29909c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992b0);
    rotate_top_y(XW(0x2a8f1c));
    rotate_top_x(XW(0x2a8e7c));
    SIDE(0x2b1fb8, 0x2990ac)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992dc);
    rotate_top_z(XW(0x2a883c));
    rotate_top_y(XW(0x2a879c));
    rotate_top_x(XW(0x2a86fc));
    OTHER(0x2b1fc8, 0x2990bc)
    touch_06097F80(t);
    aim_06098CFA(t);
    push_matrix();
    other_0609F3C8(t);
    touch_06098054(t);
    aim_06098D90(t);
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
    pop_matrix();
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a865c));
    rotate_top_x(XW(0x2a85bc));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_06099DDC(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    translate_top_x(XL(0x2a3bec));
    translate_top_y(XL(0x2a3f34));
    translate_top_z(XL(0x2a427c));
    rotate_top_z(XW(0x2a490c));
    rotate_top_y(XW(0x2a4768));
    rotate_top_x(XW(0x2a45c4));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    push_matrix();
    translate_top_y(L(0x299180));
    translate_top_z(L(0x299184));
    rotate_top_z(XW(0x2a634c));
    rotate_top_x(XW(0x2a61a8));
    TAIL(0x29903c)
    push_matrix();
    translate_top_y(L(0x2991ac));
    translate_top_z(L(0x2991b0));
    rotate_top_z(XW(0x2a6838));
    rotate_top_y(XW(0x2a6694));
    rotate_top_x(XW(0x2a64f0));
    TAIL(0x29904c)
    touch_06097D10(t);
    aim_06098B78(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299200);
    rotate_top_z(XW(0x2a562c));
    rotate_top_y(XW(0x2a5488));
    rotate_top_x(XW(0x2a52e4));
    SIDE(0x2b1f78, 0x29906c)
    touch_06097DD8(t);
    aim_06098BEA(t);
    push_matrix();
    translate_top((long *)0x29922c);
    rotate_top_x(XW(0x2a5140));
    SIDE(0x2b1f88, 0x29907c)
    touch_06097EAC(t);
    aim_06098C80(t);
    push_matrix();
    translate_top((long *)0x299258);
    rotate_top_y(XW(0x2a7be8));
    rotate_top_x(XW(0x2a7a44));
    SIDE(0x2b1f98, 0x29908c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299284);
    rotate_top_y(XW(0x2a78a0));
    rotate_top_x(XW(0x2a76fc));
    SIDE(0x2b1fa8, 0x29909c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992b0);
    rotate_top_y(XW(0x2a7f30));
    rotate_top_x(XW(0x2a7d8c));
    SIDE(0x2b1fb8, 0x2990ac)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992dc);
    rotate_top_z(XW(0x2a4f9c));
    rotate_top_y(XW(0x2a4df8));
    rotate_top_x(XW(0x2a4c54));
    OTHER(0x2b1fc8, 0x2990bc)
    touch_06097F80(t);
    aim_06098CFA(t);
    push_matrix();
    translate_top((long *)0x299308);
    rotate_top_x(XW(0x2a4ab0));
    OTHER(0x2b1fd8, 0x2990cc)
    touch_06098054(t);
    aim_06098D90(t);
    push_matrix();
    translate_top((long *)0x299334);
    rotate_top_y(XW(0x2a5cbc));
    rotate_top_x(XW(0x2a5b18));
    OTHER(0x2b1fe8, 0x2990dc)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299360);
    rotate_top_y(XW(0x2a5974));
    rotate_top_x(XW(0x2a57d0));
    OTHER(0x2b1ff8, 0x2990ec)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x29938c);
    rotate_top_y(XW(0x2a6004));
    rotate_top_x(XW(0x2a5e60));
    OTHER(0x2b2008, 0x2990fc)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_x(XW(0x2a3a48));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609A524(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    translate_top_z(XL(0x2a2f2c));
    rotate_top_y(XW(0x2a30be));
    rotate_top_x(XW(0x2a3038));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_y(XW(0x2a3574));
        rotate_top_x(XW(0x2a34ee));
        TAIL(0x29903c)
        SEEN(t->seen_tail)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_y(XW(0x2a3680));
        rotate_top_x(XW(0x2a35fa));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        SEEN(t->places[0])
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(XW(0x2a32d6));
        rotate_top_y(XW(0x2a3250));
        rotate_top_x(W(0x29920c));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        side_0609F1F2(t);
        touch_06097EAC(t);
        aim_06098C80(t);
        push_matrix();
        translate_top((long *)0x299258);
        rotate_top_y(XW(0x2a378c));
        SIDE(0x2b1f98, 0x29908c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299284);
        rotate_top_y(XW(0x2a3706));
        rotate_top_x(W(0x299290));
        SIDE(0x2b1fa8, 0x29909c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x2992b0);
        rotate_top_y(XW(0x2a3812));
        rotate_top_x(W(0x2992bc));
        SIDE(0x2b1fb8, 0x2990ac)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(XW(0x2a31ca));
        rotate_top_y(XW(0x2a3144));
        rotate_top_x(W(0x2992e8));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        other_0609F3C8(t);
        touch_06098054(t);
        aim_06098D90(t);
        push_matrix();
        translate_top((long *)0x299334);
        rotate_top_y(XW(0x2a33e2));
        OTHER(0x2b1fe8, 0x2990dc)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299360);
        rotate_top_y(XW(0x2a335c));
        rotate_top_x(W(0x29936c));
        OTHER(0x2b1ff8, 0x2990ec)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x29938c);
        rotate_top_y(XW(0x2a3468));
        rotate_top_x(W(0x299398));
        OTHER(0x2b2008, 0x2990fc)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a2ea4));
    rotate_top_y(XW(0x2a2e1e));
    rotate_top_x(XW(0x2a2d98));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609ACB0(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    AIM_FOR(ram_060B2ACC, target_a, top_matrix)
    t->target = t->target_a;
    rotate_top_y(XW(0x2a1494));
    rotate_top_x(XW(0x2a1480));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_y(XW(0x2a155c));
        rotate_top_x(XW(0x2a1548));
        TAIL(0x29903c)
        SEEN(t->seen_tail)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_z(XW(0x2a1598));
        rotate_top_y(XW(0x2a1584));
        rotate_top_x(XW(0x2a1570));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(XW(0x2a1534));
        rotate_top_y(XW(0x2a1520));
        rotate_top_x(XW(0x2a150c));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        translate_top((long *)0x29922c);
        rotate_top_x(XW(0x2a14f8));
        SIDE(0x2b1f88, 0x29907c)
        touch_06097EAC(t);
        aim_06098C80(t);
        push_matrix();
        translate_top((long *)0x299258);
        rotate_top_y(XW(0x2a15e8));
        rotate_top_x(XW(0x2a15d4));
        SIDE(0x2b1f98, 0x29908c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299284);
        rotate_top_y(XW(0x2a15c0));
        rotate_top_x(XW(0x2a15ac));
        SIDE(0x2b1fa8, 0x29909c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x2992b0);
        rotate_top_y(XW(0x2a1610));
        rotate_top_x(XW(0x2a15fc));
        SIDE(0x2b1fb8, 0x2990ac)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(W(0x2992ec));
        rotate_top_y(W(0x2992ea));
        rotate_top_x(XW(0x2a14e4));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        other_0609F3C8(t);
        touch_06098054(t);
        aim_06098D90(t);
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
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a14d0));
    rotate_top_y(XW(0x2a14bc));
    rotate_top_x(XW(0x2a14a8));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609B3C8(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    AIM_FOR(ram_060B2AD8, target_b, top_matrix)
    t->target = t->target_b;
    rotate_top_y(XW(0x2a17e8));
    rotate_top_x(XW(0x2a17d4));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_y(XW(0x2a1928));
        rotate_top_x(XW(0x2a1914));
        TAIL(0x29903c)
        SEEN(t->seen_tail)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_z(XW(0x2a1964));
        rotate_top_y(XW(0x2a1950));
        rotate_top_x(XW(0x2a193c));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(W(0x299210));
        rotate_top_y(W(0x29920e));
        rotate_top_x(XW(0x2a1888));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        side_0609F1F2(t);
        touch_06097EAC(t);
        aim_06098C80(t);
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
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(XW(0x2a1874));
        rotate_top_y(XW(0x2a1860));
        rotate_top_x(XW(0x2a184c));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        translate_top((long *)0x299308);
        rotate_top_x(XW(0x2a1838));
        OTHER(0x2b1fd8, 0x2990cc)
        touch_06098054(t);
        aim_06098D90(t);
        push_matrix();
        translate_top((long *)0x299334);
        rotate_top_y(XW(0x2a18d8));
        rotate_top_x(XW(0x2a18c4));
        OTHER(0x2b1fe8, 0x2990dc)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299360);
        rotate_top_y(XW(0x2a18b0));
        rotate_top_x(XW(0x2a189c));
        OTHER(0x2b1ff8, 0x2990ec)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x29938c);
        rotate_top_y(XW(0x2a1900));
        rotate_top_x(XW(0x2a18ec));
        OTHER(0x2b2008, 0x2990fc)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a1824));
    rotate_top_y(XW(0x2a1810));
    rotate_top_x(XW(0x2a17fc));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609BAC8(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    {
        Matrix *m = top_matrix;

        AIM_FOR(ram_060B2AE4, target_a, m)
        AIM_FOR(ram_060B2AF0, target_b, m)
    }
    rotate_top_y(XW(0x2a1ba0));
    rotate_top_x(XW(0x2a1b78));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (!t->is_a) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_x(XW(0x2a1d80));
        TAIL(0x29903c)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_x(XW(0x2a1da8));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(XW(0x2a1ce0));
        rotate_top_y(XW(0x2a1cb8));
        rotate_top_x(XW(0x2a1c90));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        translate_top((long *)0x29922c);
        rotate_top_x(XW(0x2a1c68));
        SIDE(0x2b1f88, 0x29907c)
        touch_06097EAC(t);
        aim_06098CFA(t);
        push_matrix();
        translate_top((long *)0x299258);
        rotate_top_y(XW(0x2a1df8));
        SIDE(0x2b1f98, 0x29908c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299284);
        rotate_top_y(XW(0x2a1dd0));
        rotate_top_x(W(0x299290));
        SIDE(0x2b1fa8, 0x29909c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x2992b0);
        rotate_top_y(XW(0x2a1e20));
        rotate_top_x(W(0x2992bc));
        SIDE(0x2b1fb8, 0x2990ac)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(XW(0x2a1c40));
        rotate_top_y(XW(0x2a1c18));
        rotate_top_x(XW(0x2a1bf0));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        translate_top((long *)0x299308);
        rotate_top_x(XW(0x2a1bc8));
        OTHER(0x2b1fd8, 0x2990cc)
        touch_06098054(t);
        aim_06098D90(t);
        push_matrix();
        translate_top((long *)0x299334);
        rotate_top_y(XW(0x2a1d30));
        OTHER(0x2b1fe8, 0x2990dc)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299360);
        rotate_top_y(XW(0x2a1d08));
        rotate_top_x(W(0x29936c));
        OTHER(0x2b1ff8, 0x2990ec)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x29938c);
        rotate_top_y(XW(0x2a1d58));
        rotate_top_x(W(0x299398));
        OTHER(0x2b2008, 0x2990fc)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_y(XW(0x2a1b50));
    rotate_top_x(XW(0x2a1b28));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609C26C(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    rotate_top_y(XW(0x2a2016));
    rotate_top_x(XW(0x2a1ff8));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_y(XW(0x2a21d8));
        rotate_top_x(XW(0x2a21ba));
        TAIL(0x29903c)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_y(XW(0x2a2214));
        rotate_top_x(XW(0x2a21f6));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(XW(0x2a20e8));
        rotate_top_y(XW(0x2a20ca));
        rotate_top_x(XW(0x2a20ac));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        if (t->is_d == 1) {
            push_matrix();
            side_0609F1F2(t);
            touch_06097EAC(t);
            aim_06098C80(t);
            SEEN(t->seen_end)
            push_matrix();
            translate_top((long *)0x299258);
            rotate_top_y(XW(0x2a226e));
            SIDE(0x2b1f98, 0x29908c)
            pop_matrix();
            push_matrix();
            translate_top((long *)0x299284);
            rotate_top_z(XW(0x2a2250));
            rotate_top_y(XW(0x2a2232));
            rotate_top_x(W(0x299290));
            SIDE(0x2b1fa8, 0x29909c)
            pop_matrix();
            push_matrix();
            translate_top((long *)0x2992b0);
            rotate_top_z(XW(0x2a22aa));
            rotate_top_y(XW(0x2a228c));
            rotate_top_x(W(0x2992bc));
            SIDE(0x2b1fb8, 0x2990ac)
            pop_matrix();
            pop_matrix();
        }
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(W(0x2992ec));
        rotate_top_y(W(0x2992ea));
        rotate_top_x(XW(0x2a208e));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        other_0609F3C8(t);
        touch_06098054(t);
        aim_06098D90(t);
        push_matrix();
        other_0609F402(t);
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299360);
        rotate_top_z(XW(0x2a2142));
        rotate_top_y(XW(0x2a2124));
        rotate_top_x(XW(0x2a2106));
        OTHER(0x2b1ff8, 0x2990ec)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x29938c);
        rotate_top_z(XW(0x2a219c));
        rotate_top_y(XW(0x2a217e));
        rotate_top_x(XW(0x2a2160));
        OTHER(0x2b2008, 0x2990fc)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a2070));
    rotate_top_y(XW(0x2a2052));
    rotate_top_x(XW(0x2a2034));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609C9E0(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    rotate_top_y(XW(0x2a2496));
    rotate_top_x(XW(0x2a2478));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_y(XW(0x2a263a));
        rotate_top_x(XW(0x2a261c));
        TAIL(0x29903c)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_y(XW(0x2a2676));
        rotate_top_x(XW(0x2a2658));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(W(0x299210));
        rotate_top_y(W(0x29920e));
        rotate_top_x(XW(0x2a2568));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        side_0609F1F2(t);
        touch_06097EAC(t);
        aim_06098C80(t);
        push_matrix();
        side_0609F25C(t);
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299284);
        rotate_top_z(XW(0x2a26d0));
        rotate_top_y(XW(0x2a26b2));
        rotate_top_x(XW(0x2a2694));
        SIDE(0x2b1fa8, 0x29909c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x2992b0);
        rotate_top_z(XW(0x2a272a));
        rotate_top_y(XW(0x2a270c));
        rotate_top_x(XW(0x2a26ee));
        SIDE(0x2b1fb8, 0x2990ac)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(XW(0x2a254a));
        rotate_top_y(XW(0x2a252c));
        rotate_top_x(XW(0x2a250e));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        if (t->is_e == 1) {
            push_matrix();
            other_0609F3C8(t);
            touch_06098054(t);
            aim_06098D90(t);
            SEEN(t->seen_end)
            push_matrix();
            translate_top((long *)0x299334);
            rotate_top_y(XW(0x2a25c2));
            OTHER(0x2b1fe8, 0x2990dc)
            pop_matrix();
            push_matrix();
            translate_top((long *)0x299360);
            rotate_top_z(XW(0x2a25a4));
            rotate_top_y(XW(0x2a2586));
            rotate_top_x(W(0x29936c));
            OTHER(0x2b1ff8, 0x2990ec)
            pop_matrix();
            push_matrix();
            translate_top((long *)0x29938c);
            rotate_top_z(XW(0x2a25fe));
            rotate_top_y(XW(0x2a25e0));
            rotate_top_x(W(0x299398));
            OTHER(0x2b2008, 0x2990fc)
            pop_matrix();
            pop_matrix();
        }
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_z(XW(0x2a24f0));
    rotate_top_y(XW(0x2a24d2));
    rotate_top_x(XW(0x2a24b4));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609D144(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    rotate_top_z(XW(0x2a0dd8));
    rotate_top_y(XW(0x2a0dc4));
    rotate_top_x(XW(0x2a0db0));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    push_matrix();
    translate_top_y(L(0x299180));
    translate_top_z(L(0x299184));
    rotate_top_y(XW(0x2a0eb4));
    rotate_top_x(XW(0x2a0ea0));
    TAIL(0x29903c)
    push_matrix();
    translate_top_y(L(0x2991ac));
    translate_top_z(L(0x2991b0));
    rotate_top_z(XW(0x2a0ef0));
    rotate_top_y(XW(0x2a0edc));
    rotate_top_x(XW(0x2a0ec8));
    TAIL(0x29904c)
    touch_06097D10(t);
    aim_06098B78(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299200);
    rotate_top_z(XW(0x2a0e8c));
    rotate_top_y(XW(0x2a0e78));
    rotate_top_x(XW(0x2a0e64));
    SIDE(0x2b1f78, 0x29906c)
    touch_06097DD8(t);
    aim_06098BEA(t);
    SEEN(t->seen_side)
    push_matrix();
    translate_top((long *)0x29922c);
    rotate_top_x(XW(0x2a0e50));
    SIDE(0x2b1f88, 0x29907c)
    touch_06097EAC(t);
    aim_06098C80(t);
    push_matrix();
    translate_top((long *)0x299258);
    rotate_top_y(XW(0x2a0f2c));
    SIDE(0x2b1f98, 0x29908c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299284);
    rotate_top_y(XW(0x2a0f18));
    rotate_top_x(XW(0x2a0f04));
    SIDE(0x2b1fa8, 0x29909c)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992b0);
    rotate_top_y(XW(0x2a0f54));
    rotate_top_x(XW(0x2a0f40));
    SIDE(0x2b1fb8, 0x2990ac)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992dc);
    rotate_top_z(XW(0x2a0e3c));
    rotate_top_y(XW(0x2a0e28));
    rotate_top_x(XW(0x2a0e14));
    OTHER(0x2b1fc8, 0x2990bc)
    touch_06097F80(t);
    aim_06098CFA(t);
    SEEN(t->seen_other)
    push_matrix();
    other_0609F3C8(t);
    touch_06098054(t);
    aim_06098D90(t);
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
    pop_matrix();
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_y(XW(0x2a0e00));
    rotate_top_x(XW(0x2a0dec));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609D78C(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    rotate_top_z(XW(0x2a1140));
    rotate_top_y(XW(0x2a112c));
    rotate_top_x(XW(0x2a1118));
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    push_matrix();
    translate_top_y(L(0x299180));
    translate_top_z(L(0x299184));
    rotate_top_y(XW(0x2a1280));
    rotate_top_x(XW(0x2a126c));
    TAIL(0x29903c)
    push_matrix();
    translate_top_y(L(0x2991ac));
    translate_top_z(L(0x2991b0));
    rotate_top_z(XW(0x2a12bc));
    rotate_top_y(XW(0x2a12a8));
    rotate_top_x(XW(0x2a1294));
    TAIL(0x29904c)
    touch_06097D10(t);
    aim_06098B78(t);
    pop_matrix();
    push_matrix();
    tail_0609F144(t);
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299200);
    rotate_top_z(XW(0x2a11f4));
    rotate_top_y(XW(0x2a11e0));
    rotate_top_x(XW(0x2a11cc));
    SIDE(0x2b1f78, 0x29906c)
    touch_06097DD8(t);
    aim_06098BEA(t);
    SEEN(t->seen_side)
    push_matrix();
    side_0609F1F2(t);
    touch_06097EAC(t);
    aim_06098C80(t);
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
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2992dc);
    rotate_top_z(XW(0x2a11b8));
    rotate_top_y(XW(0x2a11a4));
    rotate_top_x(XW(0x2a1190));
    OTHER(0x2b1fc8, 0x2990bc)
    touch_06097F80(t);
    aim_06098CFA(t);
    SEEN(t->seen_other)
    push_matrix();
    translate_top((long *)0x299308);
    rotate_top_x(XW(0x2a117c));
    OTHER(0x2b1fd8, 0x2990cc)
    touch_06098054(t);
    aim_06098D90(t);
    push_matrix();
    translate_top((long *)0x299334);
    rotate_top_y(XW(0x2a1230));
    OTHER(0x2b1fe8, 0x2990dc)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x299360);
    rotate_top_y(XW(0x2a121c));
    rotate_top_x(XW(0x2a1208));
    OTHER(0x2b1ff8, 0x2990ec)
    pop_matrix();
    push_matrix();
    translate_top((long *)0x29938c);
    rotate_top_y(XW(0x2a1258));
    rotate_top_x(XW(0x2a1244));
    OTHER(0x2b2008, 0x2990fc)
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_y(XW(0x2a1168));
    rotate_top_x(XW(0x2a1154));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}

void draw_0609DDD4(Jointed *t, short frame)
{
    long at[3];

    hit_06098128(t);
    push_matrix();
    touch_06097AB0(t);
    SHARE(0x29902c)
    touch_06097B34(t);
    aim_06098B18(t);
    SEEN(t->seen_at)
    show_on_radar(t->seen_at, 0x177);
    if (t->is_a == 1) {
        push_matrix();
        translate_top_y(L(0x299180));
        translate_top_z(L(0x299184));
        rotate_top_x(XW(0x2a2aec));
        TAIL(0x29903c)
        push_matrix();
        translate_top_y(L(0x2991ac));
        translate_top_z(L(0x2991b0));
        rotate_top_x(XW(0x2a2b1e));
        TAIL(0x29904c)
        touch_06097D10(t);
        aim_06098B78(t);
        pop_matrix();
        push_matrix();
        tail_0609F144(t);
        pop_matrix();
        pop_matrix();
    }
    if (t->is_b == 1) {
        push_matrix();
        translate_top((long *)0x299200);
        rotate_top_z(XW(0x2a2a24));
        rotate_top_y(XW(0x2a29f2));
        rotate_top_x(XW(0x2a29c0));
        SIDE(0x2b1f78, 0x29906c)
        touch_06097DD8(t);
        aim_06098BEA(t);
        SEEN(t->seen_side)
        push_matrix();
        side_0609F1F2(t);
        touch_06097EAC(t);
        aim_06098C80(t);
        push_matrix();
        translate_top((long *)0x299258);
        rotate_top_y(XW(0x2a2b82));
        SIDE(0x2b1f98, 0x29908c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299284);
        rotate_top_y(XW(0x2a2b50));
        rotate_top_x(W(0x299290));
        SIDE(0x2b1fa8, 0x29909c)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x2992b0);
        rotate_top_y(XW(0x2a2bb4));
        rotate_top_x(W(0x2992bc));
        SIDE(0x2b1fb8, 0x2990ac)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    if (t->is_c == 1) {
        push_matrix();
        translate_top((long *)0x2992dc);
        rotate_top_z(XW(0x2a298e));
        rotate_top_y(XW(0x2a295c));
        rotate_top_x(XW(0x2a292a));
        OTHER(0x2b1fc8, 0x2990bc)
        touch_06097F80(t);
        aim_06098CFA(t);
        SEEN(t->seen_other)
        push_matrix();
        other_0609F3C8(t);
        touch_06098054(t);
        aim_06098D90(t);
        push_matrix();
        translate_top((long *)0x299334);
        rotate_top_y(XW(0x2a2a88));
        OTHER(0x2b1fe8, 0x2990dc)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x299360);
        rotate_top_y(XW(0x2a2a56));
        rotate_top_x(W(0x29936c));
        OTHER(0x2b1ff8, 0x2990ec)
        pop_matrix();
        push_matrix();
        translate_top((long *)0x29938c);
        rotate_top_y(XW(0x2a2aba));
        rotate_top_x(W(0x299398));
        OTHER(0x2b2008, 0x2990fc)
        pop_matrix();
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top_y(L(0x299440));
    translate_top_z(L(0x299444));
    rotate_top_x(XW(0x2a28f8));
    SHARE(0x29913c)
    touch_06097BFC(t);
    aim_06098E2C(t);
    pop_matrix();
    push_matrix();
    head_0609F540(t);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x2993e4);
    SHARE(0x29911c)
    pop_matrix();
    push_matrix();
    head_0609F56C(t);
    pop_matrix();
    pop_matrix();
}
