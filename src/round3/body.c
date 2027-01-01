/* 06098524: the boss of the third episode, drawn part by part; each part turns as a table says, picture by picture */
#include "body.h"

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

void draw_06098C2C(Boss *t, short n, short m)
{
    long at[3];

    push_matrix();
    place_06099600(t, n);
    see_0609BB8C(t, at);
    t->from[0][0] = at[0];
    t->from[0][1] = at[1];
    t->from[0][2] = at[2];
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
