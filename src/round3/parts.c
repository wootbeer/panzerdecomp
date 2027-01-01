/* 0609A588: the parts of the third episode's boss: where each is, what shows that it was hit, and how it is lost */
#include "body.h"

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
    WHERE(t->from[1])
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

void lose_0609BD9C(Boss *t, int n)
{
    Lost *p;

    if (t->left > 0) {
        p = (Lost *)add_task(t, lose_0609BF28);
        PLAY(23, 127)
        p->kind = &ram_060B8944[n];
    }
}

void lose_0609BE08(Boss *t, int n)
{
    Lost *p;

    if (t->right > 0) {
        p = (Lost *)add_task(t, lose_0609C008);
        p->kind = &ram_060B8C04[n];
        PLAY(23, 127)
    }
}
