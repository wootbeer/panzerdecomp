/* 0609A588: the parts of the third episode's boss: where each is, what shows that it was hit, and how it is lost */
#include "body.h"

void draw_0609A2D4(Boss *t, short n)
{
    push_matrix();
    rotate_top_z(*TURNS(0x285d00));
    rotate_top_y(*TURNS(0x285cfe));
    rotate_top_x(*TURNS(0x29028a));
    share_06023388((void *)0x28596c);
    push_matrix();
    translate_top((long *)0x285d1c);
    rotate_top_z(TURNS(0x289b16)[n]);
    rotate_top_y(TURNS(0x289a50)[n]);
    rotate_top_x(TURNS(0x28998a)[n]);
    share_06023388((void *)0x28597c);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285d58));
    rotate_top_y(*TURNS(0x285d56));
    rotate_top_x(*TURNS(0x29029e));
    share_06023388((void *)0x28598c);
    push_matrix();
    translate_top((long *)0x285d74);
    rotate_top_z(TURNS(0x289d68)[n]);
    rotate_top_y(TURNS(0x289ca2)[n]);
    rotate_top_x(TURNS(0x289bdc)[n]);
    share_06023388((void *)0x28599c);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285db0));
    rotate_top_y(*TURNS(0x285dae));
    rotate_top_x(*TURNS(0x2902b2));
    share_06023388((void *)0x2859ac);
    push_matrix();
    translate_top((long *)0x285dcc);
    rotate_top_z(TURNS(0x289ef4)[n]);
    rotate_top_x(TURNS(0x289e2e)[n]);
    share_06023388((void *)0x2859bc);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285e08));
    rotate_top_y(*TURNS(0x285e06));
    rotate_top_x(*TURNS(0x2902c6));
    share_06023388((void *)0x2859cc);
    push_matrix();
    translate_top((long *)0x285e24);
    rotate_top_x(TURNS(0x289fba)[n]);
    share_06023388((void *)0x2859dc);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285e60));
    rotate_top_y(*TURNS(0x285e5e));
    rotate_top_x(*TURNS(0x2902da));
    share_06023388((void *)0x2859ec);
    push_matrix();
    translate_top((long *)0x285e7c);
    rotate_top_x(TURNS(0x28a080)[n]);
    share_06023388((void *)0x2859fc);
    pop_matrix();
    pop_matrix();
    push_matrix();
    rotate_top_z(*TURNS(0x285eb8));
    rotate_top_y(*TURNS(0x285eb6));
    rotate_top_x(*TURNS(0x2902ee));
    share_06023388((void *)0x285a0c);
    push_matrix();
    translate_top((long *)0x285ed4);
    rotate_top_x(TURNS(0x28a146)[n]);
    share_06023388((void *)0x285a1c);
    pop_matrix();
    pop_matrix();
}

void draw_0609A588(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285a30));
    translate_top_y(HEIGHTS(0x28c2d8)[n]);
    translate_top_z(LONG_AT(0x285a38));
    rotate_top_y(TURNS(0x28c530)[n]);
    rotate_top_x(TURNS(0x28c468)[n]);
    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
}

void draw_0609A61C(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285a30));
    translate_top_y(HEIGHTS(0x28d418)[n]);
    translate_top_z(LONG_AT(0x285a38));
    rotate_top_y(TURNS(0x28d760)[n]);
    rotate_top_x(TURNS(0x28d648)[n]);
    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
}

void draw_0609A6B0(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285a30));
    translate_top_y(HEIGHTS(0x28ed00)[n]);
    translate_top_z(LONG_AT(0x285a38));
    rotate_top_z(TURNS(0x28f200)[n]);
    rotate_top_y(TURNS(0x28f0c0)[n]);
    rotate_top_x(TURNS(0x28ef80)[n]);
    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
}

void draw_0609A718(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285a30));
    translate_top_y(HEIGHTS(0x2906c0)[n]);
    translate_top_z(LONG_AT(0x285a38));
    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
}

void draw_0609A798(Boss *t, short n)
{
    translate_top_x(LONG_AT(0x285a30));
    translate_top_y(HEIGHTS(0x290c24)[n]);
    translate_top_z(LONG_AT(0x285a38));
    share_06023388((void *)0x28586c);
    nothing_060907BE(t, t->place);
}

void draw_0609A7D8(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x28802c)[n]);
    translate_top_y(HEIGHTS(0x28834c)[n]);
    rotate_top_z(TURNS(0x2887fc)[n]);
    rotate_top_x(TURNS(0x28866c)[n]);
    share_06023388((void *)0x28586c);
}

void draw_0609A864(Boss *t, short n)
{
    translate_top_x(HEIGHTS(0x28aa30)[n]);
    translate_top_y(HEIGHTS(0x28abc0)[n]);
    translate_top_z(HEIGHTS(0x28ad50)[n]);
    rotate_top_z(TURNS(0x28b070)[n]);
    rotate_top_y(TURNS(0x28afa8)[n]);
    rotate_top_x(TURNS(0x28aee0)[n]);
    share_06023388((void *)0x28586c);
}

void draw_0609A8F4(Boss *t)
{
    push_matrix();
    translate_top((long *)0x285a5c);
    rotate_top_z(*TURNS(0x285a6c));
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(*TURNS(0x285a98));
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285ae0);
    rotate_top_z(*TURNS(0x285af0));
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(*TURNS(0x285b1c));
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285b64);
    rotate_top_x(*TURNS(0x285b70));
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(*TURNS(0x285b9c));
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609AAF8(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285a5c);
    rotate_top_z(TURNS(0x28d878)[n]);
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x28d990)[n]);
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285ae0);
    rotate_top_z(TURNS(0x28daa8)[n]);
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x28dbc0)[n]);
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285b64);
    rotate_top_x(TURNS(0x28d1e8)[n]);
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(TURNS(0x28d300)[n]);
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609AD14(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285a5c);
    rotate_top_z(TURNS(0x28f340)[n]);
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x28f480)[n]);
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285ae0);
    rotate_top_z(TURNS(0x28f5c0)[n]);
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x28f700)[n]);
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285b64);
    rotate_top_x(TURNS(0x28ea80)[n]);
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(TURNS(0x28ebc0)[n]);
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609AF30(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285a5c);
    rotate_top_z(TURNS(0x290710)[n]);
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x290738)[n]);
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285ae0);
    rotate_top_z(TURNS(0x290760)[n]);
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x290788)[n]);
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285b64);
    rotate_top_x(TURNS(0x290670)[n]);
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(TURNS(0x290698)[n]);
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609B14C(Boss *t, short n)
{
    push_matrix();
    translate_top_x(LONG_AT(0x285a5c));
    translate_top_y(HEIGHTS(0x290cb8)[n]);
    translate_top_z(LONG_AT(0x285a64));
    rotate_top_z(TURNS(0x290d96)[n]);
    rotate_top_x(TURNS(0x290d4c)[n]);
    share_06023388((void *)0x28587c);
    mark_06090B78(t, t->place);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x290de0)[n]);
    share_06023388((void *)0x28588c);
    mark_06090B7C(t, t->place);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    mark_06090C14(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_x(LONG_AT(0x285ae0));
    translate_top_y(HEIGHTS(0x290e2c)[n]);
    translate_top_z(LONG_AT(0x285ae8));
    rotate_top_z(TURNS(0x290f0a)[n]);
    rotate_top_x(TURNS(0x290ec0)[n]);
    share_06023388((void *)0x2858ac);
    mark_06090C90(t, t->place);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x290f54)[n]);
    share_06023388((void *)0x2858bc);
    mark_06090CB0(t, t->place);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    mark_06090D48(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_x(LONG_AT(0x285b64));
    translate_top_y(HEIGHTS(0x290afc)[n]);
    translate_top_z(LONG_AT(0x285b6c));
    rotate_top_x(TURNS(0x290b90)[n]);
    share_06023388((void *)0x2858dc);
    mark_06090DC4(t, t->place);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(TURNS(0x290bda)[n]);
    share_06023388((void *)0x2858ec);
    mark_06090DE4(t, t->place);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    mark_06090E7C(t, t->place);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609B3FC(Boss *t, short n)
{
    push_matrix();
    translate_top_x(LONG_AT(0x285a5c));
    translate_top_y(HEIGHTS(0x28898c)[n]);
    translate_top_z(LONG_AT(0x285a64));
    rotate_top_z(TURNS(0x288cac)[n]);
    share_06023388((void *)0x28587c);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x288e3c)[n]);
    share_06023388((void *)0x28588c);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_x(LONG_AT(0x285ae0));
    translate_top_y(HEIGHTS(0x288fcc)[n]);
    translate_top_z(LONG_AT(0x285ae8));
    rotate_top_z(TURNS(0x2892ec)[n]);
    share_06023388((void *)0x2858ac);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x28947c)[n]);
    share_06023388((void *)0x2858bc);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top_x(LONG_AT(0x285b64));
    translate_top_y(HEIGHTS(0x2876cc)[n]);
    translate_top_z(LONG_AT(0x285b6c));
    rotate_top_z(TURNS(0x287b7c)[n]);
    rotate_top_x(TURNS(0x2879ec)[n]);
    share_06023388((void *)0x2858dc);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_z(TURNS(0x287e9c)[n]);
    rotate_top_x(TURNS(0x287d0c)[n]);
    share_06023388((void *)0x2858ec);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609B61C(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285a5c);
    rotate_top_z(TURNS(0x28b138)[n]);
    share_06023388((void *)0x28587c);
    push_matrix();
    translate_top((long *)0x285a88);
    rotate_top_z(TURNS(0x28b200)[n]);
    share_06023388((void *)0x28588c);
    push_matrix();
    translate_top((long *)0x285ab4);
    share_06023388((void *)0x28589c);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285ae0);
    rotate_top_z(*TURNS(0x285af0));
    share_06023388((void *)0x2858ac);
    push_matrix();
    translate_top((long *)0x285b0c);
    rotate_top_z(TURNS(0x28b2c8)[n]);
    share_06023388((void *)0x2858bc);
    push_matrix();
    translate_top((long *)0x285b38);
    share_06023388((void *)0x2858cc);
    pop_matrix();
    pop_matrix();
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285b64);
    rotate_top_x(*TURNS(0x285b70));
    share_06023388((void *)0x2858dc);
    push_matrix();
    translate_top((long *)0x285b90);
    rotate_top_x(*TURNS(0x285b9c));
    share_06023388((void *)0x2858ec);
    push_matrix();
    translate_top((long *)0x285bbc);
    share_06023388((void *)0x2858fc);
    pop_matrix();
    pop_matrix();
    pop_matrix();
}

void draw_0609B7A2(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285be8);
    share_0609BD5C(t, (void *)0x28590c);
    see_06090A48(t, t->place);
    push_matrix();
    translate_top((long *)0x285c14);
    rotate_top_z(TURNS(0x28c5f8)[n]);
    if (t->third_lit) share_06023526((void *)0x28591c, get_06091F76(t->third_lit));
    else share_06023388((void *)0x28591c);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285c40);
    rotate_top_z(TURNS(0x28c6c0)[n]);
    if (t->third_lit) share_06023526((void *)0x28591c, get_06091F76(t->third_lit));
    else share_06023388((void *)0x28592c);
    pop_matrix();
    pop_matrix();
}

void draw_0609B8C0(Boss *t, short n)
{
    push_matrix();
    translate_top((long *)0x285be8);
    share_0609BD5C(t, (void *)0x28590c);
    see_06090A48(t, t->place);
    push_matrix();
    translate_top((long *)0x285c14);
    rotate_top_z(TURNS(0x28dcd8)[n]);
    share_06023388((void *)0x28591c);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285c40);
    rotate_top_z(TURNS(0x28ddf0)[n]);
    share_06023388((void *)0x28592c);
    pop_matrix();
    pop_matrix();
}

void draw_0609B97C(Boss *t, short n)
{
    push_matrix();
    translate_top_x(LONG_AT(0x285be8));
    translate_top_y(HEIGHTS(0x28f840)[n]);
    translate_top_z(HEIGHTS(0x28fac0)[n]);
    rotate_top_z(TURNS(0x28fe80)[n]);
    rotate_top_y(TURNS(0x28fd40)[n]);
    share_0609BD5C(t, (void *)0x28590c);
    see_06090A48(t, t->place);
    push_matrix();
    translate_top((long *)0x285c14);
    share_06023388((void *)0x28591c);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285c40);
    share_06023388((void *)0x28592c);
    pop_matrix();
    pop_matrix();
}

void draw_0609BA74(Boss *t)
{
    push_matrix();
    translate_top((long *)0x285be8);
    share_0609BD5C(t, (void *)0x28590c);
    see_06090A48(t, t->place);
    push_matrix();
    translate_top((long *)0x285c14);
    rotate_top_z(*TURNS(0x28c5f8));
    share_06023388((void *)0x28591c);
    pop_matrix();
    push_matrix();
    translate_top((long *)0x285c40);
    rotate_top_z(*TURNS(0x28c6c0));
    share_06023388((void *)0x28592c);
    pop_matrix();
    pop_matrix();
}

void draw_0609BAE6(Boss *t)
{
    push_matrix();
    translate_top((long *)0x285c6c);
    share_0609BD1A(t, (void *)0x28593c);
    see_060907C4(t, t->place);
    pop_matrix();
}

void draw_0609BB54(Boss *t)
{
    push_matrix();
    translate_top((long *)0x285c6c);
    WHERE(t->from_1)
    share_0609BD1A(t, (void *)0x28593c);
    pop_matrix();
}

void see_0609BB8C(Boss *t, long *at)
{
    push_matrix();
    translate_top((long *)ram_060B88B4);
    WHERE(at)
    transform_0601F224(at, t->low, ram_0607FD10);
    pop_matrix();
}

void see_0609BBF4(Boss *t, long *at)
{
    push_matrix();
    translate_top((long *)ram_060B88B4 + 1 * 3);
    WHERE(at)
    transform_0601F224(at, t->sides[0], ram_0607FD10);
    pop_matrix();
    push_matrix();
    translate_top((long *)ram_060B88B4 + 2 * 3);
    WHERE(at)
    transform_0601F224(at, t->sides[1], ram_0607FD10);
    pop_matrix();
    push_matrix();
    translate_top((long *)ram_060B88B4 + 3 * 3);
    WHERE(t->tail_at)
    transform_0601F224(t->tail_at, t->tail, ram_0607FD10);
    pop_matrix();
}

void share_0609BCE8(Boss *t, void *shape)
{
    if (t->lit) share_06023526(shape, get_06091F76(t->lit));
    else share_06023388(shape);
}

void share_0609BD1A(Boss *t, void *shape)
{
    if (t->other_lit) share_06023526(shape, get_06091F76(t->other_lit));
    else share_06023388(shape);
}

void share_0609BD5C(Boss *t, void *shape)
{
    if (t->third_lit) share_06023526(shape, get_06091F76(t->third_lit));
    else share_06023388(shape);
}
