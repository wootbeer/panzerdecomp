/* 060980FC: the boss of the third episode, drawn part by part; each part turns as a table says, picture by picture */
#include "body.h"
typedef void (*BossRoutine)(Boss *);
extern long ram_0607FB84[];
extern void (*ram_060B8864[2])(Boss *t, short n);
void move_06094ED0(Boss *t, long goal, long ahead, char then);
void fly_06094F00(Boss *t);
int set_way_06095144(Boss *t, int way);
char step_060951C6(Boss *t);
void go_06095352(Boss *t, BossRoutine routine);
void hit_06091056(Boss *t, struct Body **place);
void close_0609174C(Boss *t);
void step_06097D10(Boss *t);
void step_060982F0(Boss *t);
#define SHOW_IT(shape) { \
    long *move = 0, parts = 0, places = 0, depths = 0; \
    draw_0602374C((void *)shape, &move, 0, &parts, &places, &depths); \
}

void step_060980FC(Boss *t)
{
    long *at = t->at;

    switch (t->step) {
    case 0:
        t->wait = 15;
        at[11] = -78;
        at[3] = 0;
        at[4] = 0;
        at[5] = ram_0607FB84[0];
        t->half = 1;
        t->count = 16;
        t->step++;
    case 1:
        if (t->wait == 2) {
            t->count = 1;
            set_way_06095144(t, 3);
        }
        if (--t->wait <= 0) t->step++;
        break;
    case 2:
        t->wait = 108;
        at[3] = 0;
        at[5] = 0;
        move_06094ED0(t, 0, 0x7800, 4);
        t->step++;
    case 3:
        if (t->wait == 2) set_way_06095144(t, 3);
        fly_06094F00(t);
        break;
    case 4:
        go_06095352(t, step_060982F0);
        break;
    }
    t->by[0] += t->pull[0];
    t->by[1] += t->pull[1];
    t->by[2] += t->pull[2];
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    if (at[1] < 0x500) at[1] = 0x500;
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    ram_060B8864[t->half](t, t->count);
    pop_matrix();
    step_060951C6(t);
    t->age++;
    show_on_radar(t->at, 374);
    if (t->right <= 0 && t->stays) go_06095352(t, step_06097D10);
    if (t->right <= 0) close_0609174C(t);
}

void step_060982F0(Boss *t)
{
    long *at = t->at;

    switch (t->step) {
    case 0:
        t->wait = 72;
        at[3] = 0;
        at[5] = 0;
        set_way_06095144(t, 3);
        move_06094ED0(t, 0, 0x7800, 2);
        t->step++;
    case 1:
        fly_06094F00(t);
        if (t->wait == 2) {
            set_way_06095144(t, 3);
            lose_0609BE08(t, 7);
        }
        break;
    case 2:
        t->wait = 72;
        at[3] = 0;
        at[5] = 0;
        set_way_06095144(t, 3);
        move_06094ED0(t, 0, 0x7800, 0);
        t->step++;
    case 3:
        fly_06094F00(t);
        if (t->wait == 2) {
            set_way_06095144(t, 3);
            break;
        }
    }
    t->by[0] += t->pull[0];
    t->by[1] += t->pull[1];
    t->by[2] += t->pull[2];
    t->at[0] += t->by[0];
    t->at[1] += t->by[1];
    t->at[2] += t->by[2];
    if (at[1] < 0x500) at[1] = 0x500;
    hit_06091056(t, t->place);
    push_matrix();
    translate_top(t->at);
    rotate_top_y(t->aims);
    ram_060B8864[t->half](t, t->count);
    pop_matrix();
    step_060951C6(t);
    t->age++;
    show_on_radar(t->at, 374);
    if (t->right <= 0 && t->stays) go_06095352(t, step_06097D10);
    if (t->right <= 0) close_0609174C(t);
}

void draw_060984C0(void)
{
    SHOW_IT(0x285a2c)
    SHOW_IT(0x285c94)
}

void draw_06098524(Boss *t, short n)
{
    long at[3];

    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_060997C4(t, n);
    pop_matrix();
}

void draw_0609858C(Boss *t)
{
    long at[3];

    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
    see_0609BBF4(t, at);
    push_matrix();
    translate_top(HEIGHTS(0x285a5c));
    rotate_top_z(*TURNS(0x285a6c));
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285a88));
    rotate_top_z(*TURNS(0x285a98));
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285ab4));
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top(HEIGHTS(0x285ae0));
    rotate_top_z(*TURNS(0x285af0));
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285b0c));
    rotate_top_z(*TURNS(0x285b1c));
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285b38));
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top(HEIGHTS(0x285b64));
    rotate_top_x(*TURNS(0x285b70));
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285b90));
    rotate_top_x(*TURNS(0x285b9c));
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top(HEIGHTS(0x285bbc));
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    if (t->life > 0) {
        push_matrix();
        translate_top(HEIGHTS(0x285be8));
        share_0609BD5C(t, (void *)0x28590c);
        see_06090A48(t, t->place);
        push_matrix();
        translate_top(HEIGHTS(0x285c14));
        rotate_top_z(*TURNS(0x28c5f8));
        share_06023388((void *)0x28591c);
        pop_matrix();
        push_matrix();
        translate_top(HEIGHTS(0x285c40));
        rotate_top_z(*TURNS(0x28c6c0));
        share_06023388((void *)0x28592c);
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    translate_top(HEIGHTS(0x285c6c));
    share_06023388((void *)0x28593c);
    see_060907C4(t, t->place);
    pop_matrix();
}

void draw_06098864(Boss *t, short n, short m)
{
    long at[3];

    push_matrix();
    draw_0609A588(t, n);
    draw_0609B7A2(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609A8F4(t);
    pop_matrix();
    push_matrix();
    place_06099268(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_060997C4(t, m);
    pop_matrix();
    pop_matrix();
}

void draw_06098900(Boss *t, short n, short m)
{
    long at[3];

    push_matrix();
    place_06099268(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_060997C4(t, m);
    pop_matrix();
    pop_matrix();
}

void draw_06098948(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A588(t, n);
    draw_0609B7A2(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609A8F4(t);
    pop_matrix();
}

void draw_060989AC(Boss *t, short n, short other, short m)
{
    long at[3];
    short **table;

    if (other == 0) table = ram_060B8874;
    else table = ram_060B8894;
    push_matrix();
    place_06099478(t, n);
    see_0609BB8C(t, at);
    t->from_0[0] = at[0];
    t->from_0[1] = at[1];
    t->from_0[2] = at[2];
    push_matrix();
    draw_060996C0(t);
    draw_0609A030(t, table, m, n);
    pop_matrix();
    pop_matrix();
}

void see_06098A40(Boss *t, short n, short other, short m)
{
    long at[3];
    short **table;              /* as in the others, and never used */

    if (other == 0) table = ram_060B8874;
    else table = ram_060B8894;
    push_matrix();
    place_06099510(t, n);
    see_0609BB8C(t, at);
    t->from_0[0] = at[0];
    t->from_0[1] = at[1];
    t->from_0[2] = at[2];
    pop_matrix();
}

void draw_06098A88(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A718(t, n);
    if (t->life > 0) draw_0609BA74(t);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609AF30(t, n);
    pop_matrix();
}

void draw_06098AF8(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A798(t, n);
    if (t->life > 0) draw_0609BA74(t);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609B14C(t, n);
    pop_matrix();
}

void draw_06098B60(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A7D8(t, n);
    if (t->life > 0) draw_0609BA74(t);
    draw_0609BB54(t);
    see_0609BBF4(t, at);
    draw_0609B3FC(t, n);
    pop_matrix();
}

void draw_06098BAA(Boss *t, short n, short other, short m)
{
    long at[3];
    short **table;

    if (other == 0) table = ram_060B8874;
    else table = ram_060B8894;
    push_matrix();
    place_0609955C(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_06099D6C(t, table, m);
    pop_matrix();
    pop_matrix();
}

void draw_06098C2C(Boss *t, short n, short m)
{
    long at[3];

    push_matrix();
    place_06099600(t, n);
    see_0609BB8C(t, at);
    t->from_0[0] = at[0];
    t->from_0[1] = at[1];
    t->from_0[2] = at[2];
    push_matrix();
    draw_060996C0(t);
    draw_0609A2D4(t, m);
    pop_matrix();
    pop_matrix();
}

void draw_06098CA8(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A864(t, n);
    if (t->life > 0) draw_0609B7A2(t, 99);
    draw_0609BB54(t);
    see_0609BBF4(t, at);
    draw_0609B61C(t, n);
    pop_matrix();
}

void draw_06098D14(Boss *t, short n, short m)
{
    long at[3];

    push_matrix();
    draw_0609A588(t, n);
    draw_0609B7A2(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609A8F4(t);
    pop_matrix();
    push_matrix();
    place_06099268(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_060996E2(t, n);
    draw_060997C4(t, m);
    pop_matrix();
    pop_matrix();
}

void draw_06098DB0(Boss *t, short n)
{
    long at[3];

    push_matrix();
    place_060992BC(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099738(t, n);
    draw_06099D6C(t, ram_060B8874, 0);
    pop_matrix();
    pop_matrix();
}

void draw_06098DF6(Boss *t, short n)
{
    long at[3];

    push_matrix();
    draw_0609A61C(t, n);
    draw_0609B8C0(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609AAF8(t, n);
    pop_matrix();
}

void draw_06098E60(Boss *t, short n)
{
    long at[3];

    push_matrix();
    place_060992BC(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099738(t, n);
    draw_06099D6C(t, ram_060B8874, 0);
    pop_matrix();
    pop_matrix();
    push_matrix();
    draw_0609A61C(t, n);
    draw_0609B8C0(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609AAF8(t, n);
    pop_matrix();
}

void draw_06098F00(Boss *t, short n)
{
    long at[3];

    push_matrix();
    place_0609935C(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_0609976E(t, n);
    draw_06099D6C(t, ram_060B8874, 0);
    pop_matrix();
    pop_matrix();
    push_matrix();
    draw_0609A6B0(t, n);
    if (n < 15) draw_0609B97C(t, n);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609AD14(t, n);
    pop_matrix();
}

void draw_06098F82(Boss *t, short n, short other, short m)
{
    long at[3];
    short **table;

    if (other == 0) table = ram_060B8874;
    else table = ram_060B8894;
    push_matrix();
    place_060993BC(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_06099D6C(t, table, m);
    pop_matrix();
    pop_matrix();
    push_matrix();
    draw_0609A718(t, n);
    if (t->life > 0) draw_0609BA74(t);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609AF30(t, n);
    pop_matrix();
}

void draw_0609903E(Boss *t, short n, short other, short m)
{
    long at[3];
    short **table;

    if (other == 0) table = ram_060B8874;
    else table = ram_060B8894;
    push_matrix();
    place_06099438(t, n);
    see_0609BB8C(t, at);
    push_matrix();
    draw_06099652(t);
    draw_06099D6C(t, table, m);
    pop_matrix();
    pop_matrix();
    push_matrix();
    draw_0609A798(t, n);
    if (t->life > 0) draw_0609BA74(t);
    draw_0609BAE6(t);
    see_0609BBF4(t, at);
    draw_0609B14C(t, n);
    pop_matrix();
}

void draw_06099124(Boss *t, short n)
{
    push_matrix();
    translate_top_x(LONG_AT(0x287088));
    translate_top_y(LONG_AT(0x2873a8));
    rotate_top_z(*TURNS(0x2876ca));
    rotate_top_x(*TURNS(0x28753a));
    push_matrix();
    translate_top((long *)0x285cc4);
    rotate_top_y(t->turn);
    push_matrix();
    translate_top_x(HEIGHTS(0x28b648)[n]);
    translate_top_y(HEIGHTS(0x28b738)[n]);
    translate_top_z(HEIGHTS(0x28b828)[n]);
    rotate_top_y(TURNS(0x28b990)[n]);
    rotate_top_x(TURNS(0x28b918)[n]);
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_z(TURNS(0x28baf8)[n]);
    rotate_top_y(TURNS(0x28ba80)[n]);
    rotate_top_x(TURNS(0x28ba08)[n]);
    share_06023388((void *)0x28597c);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void place_06099268(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x28bef0)[n]);
    translate_top_y(HEIGHTS(0x28c080)[n]);
    translate_top_z(LONG_AT(0x285ca0));
    rotate_top_x(TURNS(0x28c210)[n]);
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_060992BC(Boss *t, short n)
{
    translate_top_y(HEIGHTS(0x28cb58)[n]);
    translate_top_z(HEIGHTS(0x28cd88)[n]);
    rotate_top_z(TURNS(0x28d0d0)[n]);
    rotate_top_x(TURNS(0x28cfb8)[n]);
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_0609935C(Boss *t, short n)
{
    translate_top_y(HEIGHTS(0x28e300)[n]);
    translate_top_z(HEIGHTS(0x28e580)[n]);
    rotate_top_y(TURNS(0x28e940)[n]);
    rotate_top_x(TURNS(0x28e800)[n]);
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_060993BC(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285c98));
    translate_top_y(HEIGHTS(0x290620)[n]);
    translate_top_z(LONG_AT(0x28cfb4));
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_06099438(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285c98));
    translate_top_y(HEIGHTS(0x290a68)[n]);
    translate_top_z(LONG_AT(0x28cfb4));
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_06099478(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x286474)[n]);
    translate_top_y(HEIGHTS(0x286604)[n]);
    translate_top_z(HEIGHTS(0x286794)[n]);
    rotate_top_z(TURNS(0x2869ec)[n]);
    rotate_top_x(TURNS(0x286924)[n]);
    share_06023388((void *)0x28594c);
}

void place_06099510(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x286474)[n]);
    translate_top_y(HEIGHTS(0x286604)[n]);
    translate_top_z(HEIGHTS(0x286794)[n]);
    rotate_top_z(TURNS(0x2869ec)[n]);
    rotate_top_x(TURNS(0x286924)[n]);
}

void place_0609955C(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x286d6c)[n]);
    translate_top_y(HEIGHTS(0x28708c)[n]);
    rotate_top_z(TURNS(0x28753c)[n]);
    rotate_top_x(TURNS(0x2873ac)[n]);
    share_0609BCE8(t, (void *)0x28594c);
    see_06090538(t, t->place);
}

void place_06099600(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x28a20c)[n]);
    translate_top_y(HEIGHTS(0x28a398)[n]);
    rotate_top_z(TURNS(0x28a6b0)[n]);
    rotate_top_y(TURNS(0x28a5ea)[n]);
    rotate_top_x(TURNS(0x28a524)[n]);
    share_06023388((void *)0x28594c);
}

void draw_06099652(Boss *t)
{
    translate_top((long *)0x285cc4);
    rotate_top_y(t->turn);
    share_06023388((void *)0x28595c);
    nothing_060907BA(t, t->place);
}

void draw_060996C0(Boss *t)
{
    translate_top((long *)0x285cc4);
    rotate_top_y(t->turn);
    share_06023388((void *)0x28595c);
}

void draw_060996E2(Boss *t, short n)
{
    translate_top((long *)0x285cc4);
    rotate_top_y(TURNS(0x28be28)[n]);
    share_06023388((void *)0x28595c);
    nothing_060907BA(t, t->place);
}

void draw_06099738(Boss *t, short n)
{
    translate_top((long *)0x285cc4);
    rotate_top_y(TURNS(0x28ca40)[n]);
    share_06023388((void *)0x28595c);
    nothing_060907BA(t, t->place);
}

void draw_0609976E(Boss *t, short n)
{
    translate_top((long *)0x285cc4);
    rotate_top_y(TURNS(0x28e1c0)[n]);
    share_06023388((void *)0x28595c);
    nothing_060907BA(t, t->place);
}

/* six legs of two halves: the upper turns as the table says, the lower as the table and its own bend */
#define LOWER(at, shape, i) \
    share_06023388((void *)(shape)); \
    hit_06090F14(t->place[i], t->power); \
    pop_matrix(); \
    pop_matrix();
void draw_060997C4(Boss *t, short n)
{
    push_matrix();
    rotate_top_z(*TURNS(0x285d00));
    rotate_top_y(*TURNS(0x285cfe));
    rotate_top_x(TURNS(0x290278)[n]);
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_z(t->lean[0]);
    rotate_top_x(TURNS(0x2902f0)[n] + t->bend[0]);
    LOWER(0, 0x28597c, 4)
    push_matrix();
    rotate_top_z(*TURNS(0x285d58));
    rotate_top_y(*TURNS(0x285d56));
    rotate_top_x(TURNS(0x29028c)[n]);
    share_06023388((void *)0x28598c);
    push_matrix();
    translate_top((long *)0x285d74);
    rotate_top_z(t->lean[1]);
    rotate_top_x(TURNS(0x290304)[n] + t->bend[1]);
    LOWER(0, 0x28599c, 5)
    push_matrix();
    rotate_top_z(*TURNS(0x285db0));
    rotate_top_y(*TURNS(0x285dae));
    rotate_top_x(TURNS(0x2902a0)[n]);
    share_06023388((void *)0x2859ac);
    push_matrix();
    translate_top((long *)0x285dcc);
    rotate_top_z(t->lean[2]);
    rotate_top_x(TURNS(0x290318)[n] + t->bend[2]);
    LOWER(0, 0x2859bc, 6)
    push_matrix();
    rotate_top_z(*TURNS(0x285e08));
    rotate_top_y(*TURNS(0x285e06));
    rotate_top_x(TURNS(0x2902b4)[n]);
    share_06023388((void *)0x2859cc);
    push_matrix();
    translate_top((long *)0x285e24);
    rotate_top_z(t->lean[3]);
    rotate_top_x(TURNS(0x29032c)[n] + t->bend[3]);
    LOWER(0, 0x2859dc, 7)
    push_matrix();
    rotate_top_z(*TURNS(0x285e60));
    rotate_top_y(*TURNS(0x285e5e));
    rotate_top_x(TURNS(0x2902c8)[n]);
    share_06023388((void *)0x2859ec);
    push_matrix();
    translate_top((long *)0x285e7c);
    rotate_top_z(t->lean[4]);
    rotate_top_x(TURNS(0x290340)[n] + t->bend[4]);
    LOWER(0, 0x2859fc, 8)
    push_matrix();
    rotate_top_z(*TURNS(0x285eb8));
    rotate_top_y(*TURNS(0x285eb6));
    rotate_top_x(TURNS(0x2902dc)[n]);
    share_06023388((void *)0x285a0c);
    push_matrix();
    translate_top((long *)0x285ed4);
    rotate_top_z(t->lean[5]);
    rotate_top_x(TURNS(0x290354)[n] + t->bend[5]);
    LOWER(0, 0x285a1c, 9)
}

/* the six legs at rest */
void draw_06099B34(Boss *t)
{
    push_matrix();
    rotate_top_zyx((short *)0x285cfc);
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_x(*TURNS(0x285d28));
    LOWER(0, 0x28597c, 4)
    push_matrix();
    rotate_top_zyx((short *)0x285d54);
    share_06023388((void *)0x28598c);
    push_matrix();
    translate_top((long *)0x285d74);
    rotate_top_x(*TURNS(0x285d80));
    LOWER(0, 0x28599c, 5)
    push_matrix();
    rotate_top_zyx((short *)0x285dac);
    share_06023388((void *)0x2859ac);
    push_matrix();
    translate_top((long *)0x285dcc);
    rotate_top_x(*TURNS(0x285dd8));
    LOWER(0, 0x2859bc, 6)
    push_matrix();
    rotate_top_zyx((short *)0x285e04);
    share_06023388((void *)0x2859cc);
    push_matrix();
    translate_top((long *)0x285e24);
    rotate_top_x(*TURNS(0x285e30));
    LOWER(0, 0x2859dc, 7)
    push_matrix();
    rotate_top_zyx((short *)0x285e5c);
    share_06023388((void *)0x2859ec);
    push_matrix();
    translate_top((long *)0x285e7c);
    rotate_top_x(*TURNS(0x285e88));
    LOWER(0, 0x2859fc, 8)
    push_matrix();
    rotate_top_zyx((short *)0x285eb4);
    share_06023388((void *)0x285a0c);
    push_matrix();
    translate_top((long *)0x285ed4);
    rotate_top_x(*TURNS(0x285ee0));
    LOWER(0, 0x285a1c, 9)
}

/* the same; two of the legs may be gone, and two stand still */
void draw_06099D6C(Boss *t, short **table, short n)
{
    push_matrix();
    rotate_top_z(*TURNS(0x285d00));
    rotate_top_y(*TURNS(0x285cfe));
    rotate_top_x(*(short *)((long)table[0] + n * 2));
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_x(*(short *)((long)table[5] + n * 2));
    LOWER(0, 0x28597c, 4)
    if (!t->left_gone) {
        push_matrix();
        rotate_top_z(*TURNS(0x285d58));
        rotate_top_y(*(short *)((long)table[2] + n * 2));
        rotate_top_x(*(short *)((long)table[1] + n * 2));
        share_06023388((void *)0x28598c);
        push_matrix();
        translate_top((long *)0x285d74);
        rotate_top_x(*(short *)((long)table[6] + n * 2));
        LOWER(0, 0x28599c, 5)
    }
    if (!t->right_gone) {
        push_matrix();
        rotate_top_zyx((short *)0x285dac);
        share_06023388((void *)0x2859ac);
        push_matrix();
        translate_top((long *)0x285dcc);
        rotate_top_x(*TURNS(0x285dd8));
        LOWER(0, 0x2859bc, 6)
    }
    push_matrix();
    rotate_top_zyx((short *)0x285e04);
    share_06023388((void *)0x2859cc);
    push_matrix();
    translate_top((long *)0x285e24);
    rotate_top_x(*TURNS(0x285e30));
    LOWER(0, 0x2859dc, 7)
    push_matrix();
    rotate_top_zyx((short *)0x285e5c);
    share_06023388((void *)0x2859ec);
    push_matrix();
    translate_top((long *)0x285e7c);
    rotate_top_x(*TURNS(0x285e88));
    LOWER(0, 0x2859fc, 8)
    push_matrix();
    rotate_top_z(*TURNS(0x285eb8));
    rotate_top_y(*(short *)((long)table[4] + n * 2));
    rotate_top_x(*(short *)((long)table[3] + n * 2));
    share_06023388((void *)0x285a0c);
    push_matrix();
    translate_top((long *)0x285ed4);
    rotate_top_x(*(short *)((long)table[7] + n * 2));
    LOWER(0, 0x285a1c, 9)
}

void draw_0609A030(Boss *t, short **table, short n, short m)
{
    push_matrix();
    rotate_top_z(*TURNS(0x285d00));
    rotate_top_y(*TURNS(0x285cfe));
    rotate_top_x(*(short *)((long)table[0] + n * 2));
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_z(TURNS(0x28608c)[m]);
    rotate_top_x(TURNS(0x285fc4)[m]);
    share_06023388((void *)0x28597c);
    pop_matrix();
    pop_matrix();
    if (!t->left_gone) {
        push_matrix();
        rotate_top_z(*TURNS(0x285d58));
        rotate_top_y(*(short *)((long)table[2] + n * 2));
        rotate_top_x(*(short *)((long)table[1] + n * 2));
        share_06023388((void *)0x28598c);
        push_matrix();
        translate_top((long *)0x285d74);
        rotate_top_x(*(short *)((long)table[6] + n * 2));
        share_06023388((void *)0x28599c);
        pop_matrix();
        pop_matrix();
    }
    if (!t->right_gone) {
        push_matrix();
        rotate_top_zyx((short *)0x285dac);
        share_06023388((void *)0x2859ac);
        push_matrix();
        translate_top((long *)0x285dcc);
        rotate_top_x(*TURNS(0x285dd8));
        share_06023388((void *)0x2859bc);
        pop_matrix();
        pop_matrix();
    }
    push_matrix();
    rotate_top_zyx((short *)0x285e04);
    share_06023388((void *)0x2859cc);
    push_matrix();
    translate_top((long *)0x285e24);
    rotate_top_x(TURNS(0x286154)[m]);
    share_06023388((void *)0x2859dc);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_zyx((short *)0x285e5c);
    share_06023388((void *)0x2859ec);
    push_matrix();
    translate_top((long *)0x285e7c);
    rotate_top_z(TURNS(0x2862e4)[m]);
    rotate_top_x(TURNS(0x28621c)[m]);
    share_06023388((void *)0x2859fc);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285eb8));
    rotate_top_z(TURNS(0x2863ac)[m]);
    rotate_top_y(*(short *)((long)table[4] + n * 2));
    rotate_top_x(*(short *)((long)table[3] + n * 2));
    share_06023388((void *)0x285a0c);
    push_matrix();
    translate_top((long *)0x285ed4);
    rotate_top_x(*(short *)((long)table[7] + n * 2));
    share_06023388((void *)0x285a1c);
    pop_matrix();
    pop_matrix();
}
