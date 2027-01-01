/* The first episode's boss: the stages of the fight, how it moves in them, and what it shoots. */
#include "boss.h"
#define SCORE(piece) ((piece).life[0] > 0 ? (piece).life[0] * 20 : 0)
/* a flash where one of its bodies was hit */
#define FLASH(t, step_, body) { \
    long *hit = (body)->touched; \
    Flash *f = (Flash *)add_task(t, step_); \
    f->at[0] = hit[0]; \
    f->at[1] = hit[1]; \
    f->at[2] = hit[2]; }
/* what is left of its parts, for the points and for the gauge */
#define COUNT(t) \
    (t)->score = SCORE((t)->b) + SCORE((t)->c) + SCORE((t)->d) + SCORE((t)->e); \
    (t)->now.is_down = 1;
/* a part of it is hurt, twice over by one kind of shot */
#define HURT(t, piece, bodies) { \
    PLAY(18, 127) \
    FLASH(t, step_0601D070, (t)->parent->bodies[(piece).which]) \
    (piece).is_hit = 1; \
    switch ((t)->parent->bodies[(piece).which]->hit.c) { \
    case 0: \
        (piece).life[0] -= 6; \
    case 6: \
        (piece).life[0] -= 6; \
        break; \
    } \
    COUNT(t) \
}
/* the body and the tail are hurt as one */
#define HURT_TAIL(t, piece, bodies) { \
    PLAY(18, 127) \
    FLASH(t, step_0601D070, (t)->parent->bodies[(piece).which]) \
    (t)->b.is_hit = 1; \
    (t)->e.is_hit = 1; \
    switch ((t)->parent->bodies[(piece).which]->hit.c) { \
    case 0: \
        (t)->e.life[0] -= 6; \
        break; \
    case 6: \
        (t)->e.life[0] -= 6; \
        break; \
    } \
    COUNT(t) \
}
/* and one part alone */
#define HURT_ONE(t, piece, bodies) { \
    PLAY(18, 127) \
    FLASH(t, step_0601D070, (t)->parent->bodies[(piece).which]) \
    (piece).is_hit = 1; \
    switch ((t)->parent->bodies[(piece).which]->hit.c) { \
    case 0: \
        (piece).life[0] -= 6; \
        break; \
    case 6: \
        (piece).life[0] -= 6; \
        break; \
    } \
    COUNT(t) \
}
/* what is hit on the body may belong to the turret or to the tail */
#define HURT_KIND(t, piece) \
    switch (kind_of_part((piece).which)) { \
    case 0: \
        (t)->d.life[0] -= 6; \
        (t)->d.is_hit = 1; \
        break; \
    case 1: \
        (t)->b.life[0] -= 6; \
        break; \
    case 2: \
        (t)->e.life[0] -= 6; \
        (t)->e.is_hit = 1; \
        break; \
    }
/* a part is shot off, and burns on; the first fire goes out when there are two more */
#define BURN(t, piece) { \
    Puff *p; \
    Fires *f; \
    p = (Puff *)add_task(t, step_06090818); \
    p->at[0] = (piece).at[0]; \
    p->at[1] = (piece).at[1]; \
    p->at[2] = (piece).at[2]; \
    f = (Fires *)add_task(t, step_06090D04); \
    f->left = 240; \
    f->wait = 16; \
    f->every = 6; \
    f->from = (piece).at; \
    if ((t)->fires == 0) (t)->fire = f; \
    if ((t)->fires == 2) (t)->fire->routine = 0; \
    add_06090D94(t, (piece).at); \
    (piece).is_down = 1; \
    PLAY(19, 127) \
    (t)->fires++; \
}

/* the claws are shot off: with them the smoke stops */
#define BURN_CLAWS(t) { \
    Puff *p = (Puff *)add_task(t, step_06090818); \
    p->at[0] = (t)->c.at[0]; \
    p->at[1] = (t)->c.at[1]; \
    p->at[2] = (t)->c.at[2]; \
    add_06090D54(t, (t)->c.at); \
    PLAY(19, 127) \
    (t)->c.is_down = 1; \
    (t)->now.is_smoking = 0; \
}

/* the next stage begins when the one before says it is over */
#define THEN(stage) \
    if (t->boss->now.is_there == 1) { \
        t->boss->step = 0; \
        t->boss->routine = (TaskRoutine)stage; \
        t->boss->now.is_there = 0; \
        t->step++; \
    }

/* what the boss is carried by: it has the bodies that can be hit, and takes the boss through its stages */
void step_060910E8(Carrier *t)
{
    int i;

    switch (t->step) {
    case 0:
        ram_06082940->b++;
        new_bodies(13, t->bodies);
        new_bodies(24, t->more_bodies);
        new_bodies(3, t->claws);
        new_bodies(2, t->turrets);
        t->bodies[0]->place.group = 2;
        add_child(0, t->bodies[0]);
        for (i = 1; i < 13; i++) add_child(t->bodies[0], t->bodies[i]);
        add_child(t->bodies[0], t->more_bodies[0]);
        i = 1;
        do {
            add_child(t->more_bodies[0], t->more_bodies[i]);
        } while (++i < 24);
        add_child(t->more_bodies[0], t->turrets[0]);
        add_child(t->more_bodies[0], t->turrets[1]);
        add_child(t->more_bodies[0], t->claws[0]);
        add_child(t->claws[0], t->claws[1]);
        add_child(t->claws[0], t->claws[2]);
        t->boss = (Boss *)add_task(t, 0);
        t->boss->a.life[0] = 170;
        t->boss->b.life[0] = 500;
        t->boss->c.life[0] = 200;
        t->boss->d.life[0] = 160;
        t->boss->e.life[0] = 160;
        t->boss->step = 0;
        t->boss->routine = (TaskRoutine)step_060915BC;
        t->boss->now.is_there = 0;
        t->step++;
    case 1:
        THEN(step_06091D48)
        break;
    case 2:
        THEN(step_06092704)
        break;
    case 3:
        THEN(step_060939C8)
        break;
    case 4:
        THEN(step_06094A40)
        break;
    case 5:
        THEN(step_06095698)
        break;
    case 6:
        THEN(step_06096040)
        break;
    case 7:
        THEN(step_06096C10)
        break;
    case 8:
        THEN(step_06097894)
        break;
    case 9:
        THEN(step_06098368)
        break;
    case 10:
        THEN(step_06098F20)
        break;
    case 11:
        if (t->boss->now.is_there == 1) {
            free_bodies_of(13, t->bodies);
            free_bodies_of(24, t->more_bodies);
            free_bodies_of(3, t->claws);
            free_bodies_of(2, t->turrets);
            t->routine = 0;
        }
        break;
    }
    show_on_radar(t->at, 375);
}

/* the first stage: what belongs to the boss is made, and four of its parts can be shot */
void step_060915BC(Boss *t)
{
    Mark *k;
    int i;

    switch (t->step) {
    case 0:
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 0;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 0;
        t->e.is_shown = 1;
        t->now.is_smoking = 1;
        t->other = (Other *)add_task(t, step_060A22EC);
        for (i = 0; i < 8; i++) {
            k = (Mark *)add_task(t, step_06099658);
            k->which = i;
        }
        PLAY(15, 127)
        t->parent->time = 73;
        t->score = (t->b.life[0] > 0 ? t->b.life[0] * 20 : 0) + (t->c.life[0] > 0 ? t->c.life[0] * 20 : 0) + (t->d.life[0] > 0 ? t->d.life[0] * 20 : 0) + (t->e.life[0] > 0 ? t->e.life[0] * 20 : 0);
        t->total = t->score + t->parent->time * 3 + 6978;
        ram_06082930.most = ram_06082930.now = t->total;
        t->step++;
    case 1:
        find_hits(t);
        step_06091884(t);
        step_06091CA8((Arriving *)t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        t->parent->time--;
        if (t->now.is_down == 1) {
            ram_06082930.now = t->total = t->score + t->parent->time * 3 + 6978;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* the hull takes no harm, only flashes; the body and the tail are hurt together, and the tail is shot off */
void step_06091884(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) HURT_TAIL(t, t->b, more_bodies)
    if (t->e.is_struck == 1) HURT_TAIL(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* it comes in from above, and stops the one that carries it */
void step_06091CA8(Arriving *t)
{
    long *at = t->at;
    Way *w;

    switch (t->state) {
    case 0:
        t->wait = 73;
        at[0] = 0;
        at[1] = 0x9b00;
        at[2] = 0x4600;
        at[3] = 0;
        at[4] = -525;
        at[5] = 0;
        t->parent->unknown_28[1] = 0;
        t->state++;
    case 1:
        if (--t->wait <= 0) t->now.is_there = 1;
        at[0] += at[3];
        at[1] += at[4];
        at[2] += at[5];
        break;
    }
    w = &ram_0607CF48;
    t->parent->at[0] = at[0] + w->at[0];
    t->parent->at[1] = at[1] + w->at[1];
    t->parent->at[2] = at[2] + w->at[2];
}

/* the seven parts of the fight; each goes on for its own time, with its own pieces, and gives points for the time left */
void step_06091D48(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->parent->time = 400;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 0;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 0;
        t->e.is_shown = 1;
        t->step++;
    case 1:
        find_hits(t);
        step_06091EF8(t);
        step_0609231C(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_060925BC((Shooting *)t);
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 5778;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* the same in the second stage */
void step_06091EF8(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) HURT_TAIL(t, t->b, more_bodies)
    if (t->e.is_struck == 1) HURT_TAIL(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* from side to side, until the other is gone or the time is over; then to the middle */
void step_0609231C(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;
    int d;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        m->speed[0] = -57;
        m->speed[1] = 0;
        m->speed[2] = 19;
        t->state++;
    case 1:
        if (m->at[0] < 0) {
            if (m->at[0] < -2560) t->parent->angle[1] += 2;
            else if (m->at[0] >= -2559) t->parent->angle[1] -= 2;
        } else if (m->at[0] > 0) {
            if (m->at[0] < 2560) t->parent->angle[1] += 2;
            else if (m->at[0] >= 2561) t->parent->angle[1] -= 2;
        }
        {
            long x;

            *&x = m->at[0];
            if (*&x < -5120 || *&x > 5120) {
                m->speed[0] *= -1;
                m->speed[2] *= -1;
            }
        }
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        if (t->other->life <= 0 || --t->parent->time <= 0) {
            t->other->step++;
            t->state++;
        }
        break;
    case 2:
        APPROACH(m->at[0], 0, 57)
        APPROACH(m->at[2], 0x4600, 19)
        TURN_TO(t->parent->angle[1], 0, 2)
        {
            long *p;

            *&p = m->at;
            if ((*&p)[0] == 0 && (*&p)[2] == 0x4600) {
                t->now.is_there = 1;
                w->flags |= 1;
                w->next = 165;
            }
        }
        break;
    }
    t->parent->at[0] = m->at[0] + w->at[0];
    t->parent->at[1] = m->at[1] + w->at[1];
    t->parent->at[2] = m->at[2] + w->at[2];
}

/* two shots, and then one after the other */
void step_060925BC(Shooting *t)
{
    Shot *s;

    if (t->life[0] <= 0) return;
    {
        switch (t->state) {
        case 0:
            t->wait = 40;
            t->state++;
        case 1:
            if (--t->wait <= 0) {
                PLAY(23, 127)
                s = (Shot *)add_task(t, step_0601B890);
                s->kind = ram_060B3504;
                s->at[0] = t->at[0];
                s->at[1] = t->at[1];
                s->at[2] = t->at[2];
                s->speed = 384;
                t->wait = 16;
                t->state++;
            }
            break;
        case 2:
            if (--t->wait <= 0) {
                PLAY(23, 127)
                s = (Shot *)add_task(t, step_0601B890);
                s->kind = ram_060B3504;
                s->at[0] = t->at[0];
                s->at[1] = t->at[1];
                s->at[2] = t->at[2];
                s->speed = 384;
                t->wait = 80;
                t->state = 1;
            }
            break;
        case 3:;
        }
    }
}

void step_06092704(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 505;
        t->step++;
    case 1:
        find_hits(t);
        step_060928C0(t);
        step_06093096(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06093452(t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 4263;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

void step_06093096(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        t->state++;
    case 1:
        if (w->now < 165) {
            t->parent->at[0] = m->at[0] + w->at[0];
            t->parent->at[1] = m->at[1] + w->at[1];
            t->parent->at[2] = m->at[2] + w->at[2];
            break;
        }
        t->state++;
    case 2:
        t->left = 24;
        m->speed[0] = -86745;
        m->pull[0] = 956;
        m->speed[1] = -7228;
        m->pull[1] = -159;
        m->speed[2] = 0;
        m->pull[2] = -478;
        t->state++;
    case 3:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    case 4:
        t->left = 66;
        m->speed[1] += -14831;
        t->state++;
    case 5:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    case 6:
        t->left = 80;
        m->speed[0] = 0;
        m->pull[0] = 450;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = -65536;
        m->pull[2] = 819;
        m->speed[1] += -73728;
        t->state++;
    case 7:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    case 8:
        t->left = 304;
        m->speed[0] = 0;
        m->speed[1] = -19660;
        m->speed[2] = 0;
        m->pull[0] = 0;
        m->pull[1] = 491;
        m->pull[2] = 0;
        t->state++;
    case 9:
        if (--t->left <= 0) t->now.is_there = 1;
        {
            long x;

            *&x = m->speed[1];
            if (*&x < -19660 || *&x > 19660) m->pull[1] *= -1;
        }
        CARRY(t->parent, m)
        t->parent->at[1] -= 8;
        t->parent->at[2] += w->speed;
        break;
    }
}

void step_060939C8(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->now.is_first = 0;
        t->parent->time = 237;
        t->step++;
    case 1:
        find_hits(t);
        step_06093B90(t);
        step_060944AA(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06094734(t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 3552;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* what is hit in the second stage: the hull and the claws only flash, the body, the turret and the tail can be shot off */
void step_060928C0(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            HURT_KIND(t, t->b)
            break;
        case 6:
            HURT_KIND(t, t->b)
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->c.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->claws[t->c.which])
    }
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_TAIL(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* its fifth gun turns after the player */
#define AIM_E(t) { \
    int d; \
    away[0] = t->e.at[0] - player[0]; \
    away[1] = t->e.at[1] - player[1]; \
    away[2] = t->e.at[2] - player[2]; \
    angles_of(away, angle); \
    TURN_TO(t->angle_e, angle[1], 34) \
}

/* its fifth gun, once uncovered, aims, shoots twice and lets go of what it holds */
void step_06093452(Boss *t)
{
    long away[3];
    short angle[4];
    Shot *s;
    long *player = ram_0607FB70;

    switch (t->firing) {
    case 0:
        t->wait = 255;
        t->firing++;
    case 1:
        if (--t->wait > 0) break;
        t->firing++;
        break;
    case 2:
        t->wait = 80;
        t->firing++;
    case 3:
        if (--t->wait <= 0) t->firing++;
        AIM_E(t)
        break;
    case 4:
        if (t->e.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->e.at[0];
            s->at[1] = t->e.at[1];
            s->at[2] = t->e.at[2];
            s->speed = 256;
        }
        t->wait = 12;
        t->firing++;
    case 5:
        if (--t->wait <= 0) {
            if (t->e.life[0] > 0) {
                PLAY(23, 127)
                s = (Shot *)add_task(t, step_0601B890);
                s->kind = ram_060B3504;
                s->at[0] = t->e.at[0];
                s->at[1] = t->e.at[1];
                s->at[2] = t->e.at[2];
                s->speed = 256;
            }
            t->wait = 48;
            t->firing++;
        }
        AIM_E(t)
        break;
    case 6:
        if (--t->wait <= 0) {
            t->other = (Other *)add_task(t, step_0609BB78);
            t->now.is_first = 1;
            t->firing++;
        }
        AIM_E(t)
        break;
    case 7:
        AIM_E(t)
        {
            int d;

            away[0] = player[0] - t->d.at[0];
            away[1] = player[1] - t->d.at[1];
            away[2] = player[2] - t->d.at[2];
            angles_of(away, angle);
            TURN_TO(t->angle, angle[1], 22)
        }
        break;
    }
}

/* every piece can be hit */
void step_06093B90(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            HURT_KIND(t, t->b)
            break;
        case 6:
            HURT_KIND(t, t->b)
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->c.is_struck == 1) HURT(t, t->c, claws)
    if (!t->c.is_down && t->c.life[0] <= 0) BURN_CLAWS(t)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_ONE(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* three curves, one after the other */
void step_060944AA(Boss *t)
{
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += ram_0607CF48.speed;
        m->at[0] = t->parent->at[0] - ram_0607CF48.at[0];
        m->at[1] = t->parent->at[1] - ram_0607CF48.at[1];
        m->at[2] = t->parent->at[2] - ram_0607CF48.at[2];
        t->left = 54;
        m->speed[0] = 0;
        m->pull[0] = 0;
        m->speed[1] = -2390;
        m->pull[1] = 0;
        m->speed[2] = 0;
        m->pull[2] = -1307;
        t->state++;
    case 1:
        if (--t->left <= 0) t->state++;
        MOVE(m)
        break;
    case 2:
        t->left = 91;
        m->speed[0] = 0;
        m->pull[0] = 517;
        m->speed[1] = -2868;
        m->pull[1] = 0;
        m->speed[2] = -0xe011;
        m->pull[2] = 627;
        t->state++;
    case 3:
        if (--t->left <= 0) t->state++;
        MOVE(m)
        break;
    case 4:
        t->left = 91;
        m->speed[0] = 0xd4dd;
        m->pull[0] = -596;
        m->speed[1] = 1434;
        m->pull[1] = 0;
        m->speed[2] = 0;
        m->pull[2] = 517;
        t->state++;
    case 5:
        if (--t->left <= 0) t->now.is_there = 1;
        MOVE(m)
        break;
    }
    t->parent->at[0] = m->at[0] + ram_0607CF48.at[0];
    t->parent->at[1] = m->at[1] + ram_0607CF48.at[1];
    t->parent->at[2] = m->at[2] + ram_0607CF48.at[2];
}

/* its fourth gun turns towards the player; it and the fifth shoot */
void step_06094734(Boss *t)
{
    long away[3];
    short angle[4];
    Shot *s;

    if (t->d.life[0] <= 0) return;
    away[0] = ram_0607FB70[0] - t->d.at[0];
    away[1] = ram_0607FB70[1] - t->d.at[1];
    away[2] = ram_0607FB70[2] - t->d.at[2];
    angles_of(away, angle);
    {
        int d;

        TURN_TO(t->angle, angle[1], 22)
    }
    switch (t->firing) {
    case 0:
        if (t->e.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->e.at[0];
            s->at[1] = t->e.at[1];
            s->at[2] = t->e.at[2];
            s->speed = 256;
        }
        t->wait = 12;
        t->firing++;
    case 1:
        if (--t->wait > 0) break;
        if (t->e.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->e.at[0];
            s->at[1] = t->e.at[1];
            s->at[2] = t->e.at[2];
            s->speed = 256;
        }
        t->wait = 28;
        t->firing++;
        break;
    case 2:
        if (--t->wait > 0) break;
        if (t->d.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->d.at[0];
            s->at[1] = t->d.at[1];
            s->at[2] = t->d.at[2];
            s->speed = 256;
        }
        t->wait = 16;
        t->firing++;
        break;
    case 3:
        if (--t->wait > 0) break;
        if (t->d.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->d.at[0];
            s->at[1] = t->d.at[1];
            s->at[2] = t->d.at[2];
            s->speed = 256;
        }
        t->wait = 60;
        t->firing = 2;
        break;
    case 4:
        break;
    }
}

void step_06094A40(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->parent->time = 360;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 1;
        t->e.is_there = 0;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 1;
        t->e.is_shown = 0;
        t->step++;
    case 1:
        find_hits(t);
        step_06094BF0(t);
        step_06095290(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06095480(t);
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 2472;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* what hits the body hurts the turret with it, and one claw can be shot off */
void step_06094BF0(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        t->d.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            t->d.life[0] -= 6;
        case 6:
            t->d.life[0] -= 6;
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->c.is_struck == 1) HURT(t, t->c, claws)
    if (!t->c.is_down && t->c.life[0] <= 0) BURN_CLAWS(t)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
}

/* it comes from where it is and goes between two places until its time is over, and then to where the next part begins */
void step_06095290(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        m->speed[0] = -57;
        m->speed[1] = 19;
        m->speed[2] = -44;
        t->state++;
    case 1:
        TURN_BACK(m, 0xc00, 0x2100)
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        if (--t->parent->time <= 0 || t->other->life <= 0) {
            t->other->step++;
            t->state++;
        }
        break;
    case 2:
        APPROACH(m->at[0], 0x2100, 57)
        APPROACH(m->at[1], 0xc00, 19)
        APPROACH(m->at[2], -0x2500, 44)
        WHEN_AT(m->at, 0x2100, 0xc00, -0x2500) {
            t->now.is_there = 1;
            w->flags |= 1;
            w->next = 207;
        }}
        break;
    }
    t->parent->at[0] = m->at[0] + w->at[0];
    t->parent->at[1] = m->at[1] + w->at[1];
    t->parent->at[2] = m->at[2] + w->at[2];
}

/* it turns to the dragon and shoots like step_060925BC */
void step_06095480(Boss *t)
{
    Shot *s;

    if (t->d.life[0] <= 0) return;
    {
        long away[3];
        short angle[4];
        int d;

        away[0] = ram_0607FB70[0] - t->d.at[0];
        away[1] = ram_0607FB70[1] - t->d.at[1];
        away[2] = ram_0607FB70[2] - t->d.at[2];
        angles_of(away, angle);
        TURN_TO(t->angle, angle[1], 22)
    }
    switch (t->firing) {
    case 0:
        t->wait = 40;
        t->firing++;
    case 1:
        if (--t->wait <= 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->d.at[0];
            s->at[1] = t->d.at[1];
            s->at[2] = t->d.at[2];
            s->speed = 256;
            t->wait = 16;
            t->firing++;
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->d.at[0];
            s->at[1] = t->d.at[1];
            s->at[2] = t->d.at[2];
            s->speed = 256;
            t->wait = 80;
            t->firing = 1;
        }
        break;
    case 3:;
    }
}

void step_06095698(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 0;
        t->b.is_there = 1;
        t->c.is_there = 1;
        t->d.is_there = 0;
        t->e.is_there = 0;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 1;
        t->d.is_shown = 0;
        t->e.is_shown = 1;
        t->parent->time = 202;
        t->step++;
    case 1:
        find_hits(t);
        step_06095854(t);
        step_06095C50(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        step_06095F4C((Falling *)t);
        t->parent->time--;
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 1866;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* what its body and its head go through when they are hit: the body burns on once it is shot off */
void step_06095854(Boss *t)
{
    Puff *p;

    if (t->b.is_struck == 1) HURT(t, t->b, more_bodies)
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->c.is_struck == 1) HURT(t, t->c, claws)
    if (!t->c.is_down && t->c.life[0] <= 0) {
        p = (Puff *)add_task(t, step_06090818);
        p->at[0] = t->c.at[0];
        p->at[1] = t->c.at[1];
        p->at[2] = t->c.at[2];
        add_06090D54(t, t->c.at);
        PLAY(19, 127)
        t->c.is_down = 1;
        t->now.is_smoking = 0;
    }
}

void step_06095C50(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        t->state++;
    case 1:
        if (w->now != 207) {
            t->parent->at[0] = m->at[0] + w->at[0];
            t->parent->at[1] = m->at[1] + w->at[1];
            t->parent->at[2] = m->at[2] + w->at[2];
            break;
        }
        t->state++;
    case 2:
        t->left = 22;
        m->speed[0] = 0;
        m->pull[0] = -1254;
        m->speed[1] = 57336;
        m->pull[1] = 1003;
        m->speed[2] = 91738;
        m->pull[2] = -4013;
        t->state++;
    case 3:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    case 4:
        t->left = 100;
        m->speed[0] = -32768;
        m->pull[0] = 104;
        m->speed[1] = 1310;
        m->pull[1] = -13;
        m->speed[2] = 0;
        m->pull[2] = 707;
        t->state++;
    case 5:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    case 6:
        t->left = 60;
        m->speed[0] = -50244;
        m->pull[0] = 1055;
        m->speed[1] = -26214;
        m->pull[1] = 145;
        m->speed[2] = 50244;
        m->pull[2] = -327;
        t->state++;
    case 7:
        if (--t->left <= 0) t->now.is_there = 1;
        CARRY(t->parent, m)
        t->parent->at[2] += w->speed;
        break;
    }
}

/* what was done to one part is taken from the whole, with an explosion */
void step_06095F4C(Falling *t)
{
    Puff *p;

    switch (t->state) {
    case 0:
        t->wait = 114;
        t->state++;
    case 1:
        if (--t->wait > 0) break;
        if (t->harm > 0) {
            t->life = t->life - t->harm * 20;
            t->harm = 0;
            p = (Puff *)add_task(t, step_06090818);
            p->at[0] = t->at[0];
            p->at[1] = t->at[1];
            p->at[2] = t->at[2];
            add_06090D54(t, t->at);
            PLAY(19, 127)
            t->b.is_down = 1;
            t->a.is_on = 0;
        }
        t->state++;
        break;
    case 2:
        break;
    }
}

void step_06096040(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 146;
        t->step++;
    case 1:
        find_hits(t);
        step_060961F4(t);
        step_06096902(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        translate_top_y(t->c.at[1] + 1024);
        translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
        draw_0609BB40(0);
        pop_matrix();
        t->parent->time--;
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 1428;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* the claws are gone */
#undef COUNT
#define COUNT(t) \
    (t)->score = SCORE((t)->b) + SCORE((t)->d) + SCORE((t)->e); \
    (t)->now.is_down = 1;
void step_060961F4(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            HURT_KIND(t, t->b)
            break;
        case 6:
            HURT_KIND(t, t->b)
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_TAIL(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* away from the way and ahead of it in four curves */
void step_06096902(Boss *t)
{
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += ram_0607CF48.speed;
        t->left = 50;
        m->speed[0] = 5242;
        m->speed[1] = 17563;
        m->speed[2] = -70778;
        t->state++;
    case 1:
        if (--t->left <= 0) t->state++;
        t->parent->at[0] += m->speed[0] >> 8;
        t->parent->at[1] += m->speed[1] >> 8;
        t->parent->at[2] += m->speed[2] >> 8;
        t->parent->at[2] += ram_0607CF48.speed;
        break;
    case 2:
        t->left = 28;
        m->speed[0] = 6826;
        m->pull[0] = 1738;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = -34133;
        m->pull[2] = 497;
        t->state++;
    case 3:
        if (--t->left <= 0) t->state++;
        CARRY(t->parent, m)
        t->parent->at[2] += ram_0607CF48.speed;
        break;
    case 4:
        t->left = 32;
        m->speed[0] = 57943;
        m->speed[1] = 0;
        m->speed[2] = -21279;
        t->state++;
    case 5:
        if (--t->left <= 0) t->state++;
        t->parent->at[0] += m->speed[0] >> 8;
        t->parent->at[1] += m->speed[1] >> 8;
        t->parent->at[2] += m->speed[2] >> 8;
        t->parent->at[2] += ram_0607CF48.speed;
        break;
    case 6:
        t->left = 35;
        m->speed[0] = 63301;
        m->pull[0] = -782;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = -18618;
        m->pull[2] = -10;
        t->state++;
    case 7:
        if (--t->left <= 0) t->now.is_there = 1;
        CARRY(t->parent, m)
        t->parent->at[2] += ram_0607CF48.speed;
        break;
    }
}

void step_06096C10(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->parent->time = 300;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->is_bare = 0;
        t->step++;
    case 1:
        find_hits(t);
        step_06096DD4(t);
        step_06097500(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        if (!t->is_bare) {
            translate_top_y(t->c.at[1] + 1024);
            translate_top_z(t->c.at[2] - t->parent->at[2] - 512);
            draw_0609BB40(0);
        }
        pop_matrix();
        step_060976D4(t);
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score + t->parent->time * 3 + 528;
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* the same as step_060961F4 */
void step_06096DD4(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            HURT_KIND(t, t->b)
            break;
        case 6:
            HURT_KIND(t, t->b)
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_TAIL(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* like step_06095290, with other places */
void step_06097500(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        m->speed[0] = 19;
        m->speed[1] = 29;
        m->speed[2] = 28;
        t->state++;
    case 1:
        TURN_BACK(m, 0x2799, 0x2c11)
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        if (--t->parent->time <= 0) t->state++;
        break;
    case 2:
        APPROACH(m->at[0], 0x2c11, 19)
        APPROACH(m->at[1], 0xe4c, 29)
        APPROACH(m->at[2], 0x5d5, 28)
        WHEN_AT(m->at, 0x2c11, 0xe4c, 0x5d5) {
            t->now.is_there = 1;
            w->flags |= 1;
            w->next = 228;
        }}
        break;
    }
    t->parent->at[0] = m->at[0] + w->at[0];
    t->parent->at[1] = m->at[1] + w->at[1];
    t->parent->at[2] = m->at[2] + w->at[2];
}

/* three of step_0609999C, one after the other */
void step_060976D4(Boss *t)
{
    Launched *s;

    switch (t->firing) {
    case 0:
        t->wait = 40;
        t->firing++;
    case 1:
        if (--t->wait <= 0) {
            s = (Launched *)add_task(t, step_0609999C);
            s->which = 0;
            s->motion.at[0] = t->c.at[0];
            s->motion.at[1] = t->c.at[1] + 1024;
            s->motion.at[2] = t->c.at[2] - 512;
            PLAY(25, 127)
            t->wait = 130;
            t->firing++;
        }
        break;
    case 2:
        if (--t->wait <= 0) {
            s = (Launched *)add_task(t, step_0609999C);
            s->which = 1;
            s->motion.at[0] = t->c.at[0];
            s->motion.at[1] = t->c.at[1] + 1024;
            s->motion.at[2] = t->c.at[2] - 512;
            PLAY(25, 127)
            t->wait = 120;
            t->firing++;
        }
        break;
    case 3:
        if (--t->wait <= 0) {
            s = (Launched *)add_task(t, step_0609999C);
            s->which = 2;
            s->motion.at[0] = t->c.at[0];
            s->motion.at[1] = t->c.at[1] + 1024;
            s->motion.at[2] = t->c.at[2] - 512;
            PLAY(25, 127)
            t->is_bare = 1;
            t->firing++;
        }
        break;
    case 4:;
    }
}

void step_06097894(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 0;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 176;
        t->step++;
    case 1:
        find_hits(t);
        step_06097A1C(t);
        step_0609811A(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        pop_matrix();
        t->parent->time--;
        if (t->now.is_down == 1) {
            t->total = t->score + t->parent->time * 3;
            t->total > 1 ? (ram_06082938 = t->total) : (ram_06082938 = 1);
            t->now.is_down = 0;
        }
        break;
    default:
        break;
    }
}

/* the body isn't hurt with the tail any more */
void step_06097A1C(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            HURT_KIND(t, t->b)
            break;
        case 6:
            HURT_KIND(t, t->b)
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_ONE(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* it waits for the way to reach 228, and flies off in a bend */
void step_0609811A(Boss *t)
{
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        t->state++;
    case 1:
        if (w->now != 228) {
            t->parent->at[0] = m->at[0] + w->at[0];
            t->parent->at[1] = m->at[1] + w->at[1];
            t->parent->at[2] = m->at[2] + w->at[2];
            break;
        }
        t->state++;
    case 2:
        t->left = 73;
        m->speed[0] = -0x8579;
        m->pull[0] = 129;
        m->speed[1] = 0x304d;
        m->pull[1] = 0;
        m->speed[2] = 0x29331;
        m->pull[2] = -0x75d;
        t->state++;
    case 3:
        if (--t->left <= 0) t->state++;
        t->parent->angle[1] -= 13;
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0] >> 8;
        m->at[1] += m->speed[1] >> 8;
        m->at[2] += m->speed[2] >> 8;
        t->parent->at[0] = m->at[0] + w->at[0];
        t->parent->at[1] = m->at[1] + w->at[1];
        t->parent->at[2] = m->at[2] + w->at[2];
        break;
    case 4:
        t->a.is_shown = 1;
        t->b.is_shown = 1;
        t->left = 73;
        m->speed[0] = -0x28dd3;
        m->speed[1] = 0;
        m->speed[2] = 0x1b4d;
        t->state++;
    case 5:
        if (--t->left <= 0) t->now.is_there = 1;
        t->parent->at[0] += m->speed[0] >> 8;
        t->parent->at[1] += m->speed[1] >> 8;
        t->parent->at[2] += m->speed[2] >> 8;
        break;
    }
}

/* the last part of the fight: with no points left it goes off */
void step_06098368(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->firing = 0;
        t->a.is_there = 1;
        t->b.is_there = 1;
        t->c.is_there = 0;
        t->d.is_there = 1;
        t->e.is_there = 1;
        t->a.is_shown = 0;
        t->b.is_shown = 1;
        t->c.is_shown = 0;
        t->d.is_shown = 1;
        t->e.is_shown = 1;
        t->parent->time = 600;
        t->step++;
    case 1:
        find_hits(t);
        step_0609856C(t);
        step_06098B44((Swaying *)t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        pop_matrix();
        step_06098C68(t);
        if (t->now.is_down == 1) {
            ram_06082938 = t->total = t->score;
            t->now.is_down = 0;
            if (t->total <= 0) {
                Puff *p;

                ram_06082940[0].c++;
                p = (Puff *)add_task(t, step_06090818);
                p->at[0] = t->a.at[0];
                p->at[1] = t->a.at[1];
                p->at[2] = t->a.at[2];
                add_06090D54(t, t->a.at);
                PLAY(19, 127)
                t->a.is_down = 1;
                t->now.is_there = 1;
            }
        }
        break;
    }
}

/* in the end only the body counts */
#undef COUNT
#define COUNT(t) \
    (t)->b.life[0] > 0 ? ((t)->score = (t)->b.life[0] * 20) : ((t)->score = 0); \
    (t)->now.is_down = 1;
void step_0609856C(Boss *t)
{
    if (t->a.is_struck == 1) {
        PLAY(17, 127)
        FLASH(t, step_0601D0BA, t->parent->bodies[t->a.which])
    }
    if (t->b.is_struck == 1) {
        PLAY(18, 127)
        FLASH(t, step_0601D070, t->parent->more_bodies[t->b.which])
        if (t->b.life[0] > 0) t->b.is_hit = 1;
        switch (t->parent->more_bodies[t->b.which]->hit.c) {
        case 0:
            t->b.life[0] -= 6;
            break;
        case 6:
            t->b.life[0] -= 6;
            break;
        }
        COUNT(t)
    }
    if (!t->b.is_down && t->b.life[0] <= 0) BURN(t, t->b)
    if (t->d.is_struck == 1) HURT_ONE(t, t->d, turrets)
    if (!t->d.is_down && t->d.life[0] <= 0) BURN(t, t->d)
    if (t->e.is_struck == 1) HURT_ONE(t, t->e, turrets)
    if (!t->e.is_down && t->e.life[0] <= 0) BURN(t, t->e)
}

/* forth and back beside the way */
void step_06098B44(Swaying *t)
{
    long most = 0x8000;
    Way *w = &ram_0607CF48;
    Motion *m = &t->motion;

    switch (t->state) {
    case 0:
        t->parent->at[2] += w->speed;
        m->at[0] = t->parent->at[0] - w->at[0];
        m->at[1] = t->parent->at[1] - w->at[1];
        m->at[2] = t->parent->at[2] - w->at[2];
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = most;
        m->pull[0] = 0;
        m->pull[1] = 0;
        m->pull[2] = -245;
        t->state++;
    case 1:
        if (m->speed[2] > most) {
            m->speed[2] = most;
            m->pull[2] = -245;
        } else if (m->speed[2] < -0x8000) {
            m->speed[2] = -0x8000;
            m->pull[2] = 245;
        }
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0] >> 8;
        m->at[1] += m->speed[1] >> 8;
        m->at[2] += m->speed[2] >> 8;
        break;
    }
    t->parent->at[0] = m->at[0] + w->at[0];
    t->parent->at[1] = m->at[1] + w->at[1];
    t->parent->at[2] = m->at[2] + w->at[2];
}

/* it turns to the dragon and shoots, three at first and up to ten in a row, and then it goes off by itself */
void step_06098C68(Boss *t)
{
    Shot *s;
    Puff *p;

    if (t->e.life[0] <= 0) return;
    {
        long away[3];
        short angle[4];
        int d;

        away[0] = t->e.at[0] - ram_0607FB70[0];
        away[1] = t->e.at[1] - ram_0607FB70[1];
        away[2] = t->e.at[2] - ram_0607FB70[2];
        angles_of(away, angle);
        angle[1] -= t->parent->angle[1];
        TURN_TO(t->angle_e, angle[1], 22)
    }
    switch (t->firing) {
    case 0:
        t->wait = 600;
        t->in_a_row = 3;
        t->times = 0;
        t->to_shoot = 3;
        t->firing++;
    case 1:
        if (--t->wait <= 0) t->firing++;
        break;
    case 2:
        if (t->e.life[0] > 0) {
            PLAY(23, 127)
            s = (Shot *)add_task(t, step_0601B890);
            s->kind = ram_060B3504;
            s->at[0] = t->e.at[0];
            s->at[1] = t->e.at[1];
            s->at[2] = t->e.at[2];
            s->speed = 256;
        }
        if (--t->to_shoot <= 0) {
            t->wait = 140;
            t->firing++;
        } else {
            t->wait = 12;
            t->firing = 1;
        }
        break;
    case 3:
        if (t->in_a_row >= 10) {
            p = (Puff *)add_task(t, step_06090818);
            p->at[0] = t->a.at[0];
            p->at[1] = t->a.at[1];
            p->at[2] = t->a.at[2];
            add_06090D54(t, t->a.at);
            PLAY(19, 127)
            t->a.is_down = 1;
            t->now.is_there = 1;
        } else {
            if (++t->times >= 5) {
                t->in_a_row++;
                t->times = 0;
            }
            t->to_shoot = t->in_a_row;
            t->firing = 1;
        }
        break;
    }
}

/* nothing of it can be hit any more */
void step_06098F20(Boss *t)
{
    switch (t->step) {
    case 0:
        t->state = 0;
        t->a.is_there = 0;
        t->b.is_there = 0;
        t->c.is_there = 0;
        t->d.is_there = 0;
        t->e.is_there = 0;
        t->a.is_shown = 0;
        t->b.is_shown = 0;
        t->c.is_shown = 0;
        t->d.is_shown = 0;
        t->e.is_shown = 0;
        t->a.can_be_shot |= 2;
        t->b.can_be_shot |= 2;
        t->c.can_be_shot |= 2;
        t->d.can_be_shot |= 2;
        t->e.can_be_shot |= 2;
        t->can_be_shot[0] |= 2;
        t->can_be_shot[1] |= 2;
        t->step++;
    case 1:
        step_06099086(t);
        push_matrix();
        translate_top(t->parent->at);
        rotate_top_zyx(t->parent->angle);
        draw_0609A594(t);
        translate_top_y(-t->parent->at[1]);
        draw_0609BB10();
        pop_matrix();
    }
}

/* it is beaten: it rises, turns over and falls, and bursts all the way */
void step_06099086(Boss *t)
{
    Motion *m = &t->motion;
    Way *w = &ram_0607CF48;
    Puff *p;

    switch (t->state) {
    case 0:
        t->parent->at[0] += w->side;
        t->parent->at[2] += w->speed;
        APPROACH(t->parent->at[1], 0x3200, 64)
        if (t->parent->at[1] == 0x3200) t->state++;
        break;
    case 1:
        t->parent->time = 0;
        t->now.is_turning = 1;
        m->speed[0] = w->side;
        m->speed[2] = -64;
        t->state++;
    case 2:
        t->parent->at[1] = ram_060B63E0[t->parent->time];
        m->speed[0] += 2;
        t->parent->at[0] += m->speed[0];
        m->speed[2] += -1;
        t->parent->at[2] += m->speed[2];
        if (t->parent->time == 80) add_task(t, step_0609933C);
        if (++t->parent->time >= 160) t->state++;
        if (t->parent->time > 42) {
            if (t->parent->time == 43) {
                PLAY(16, 127)
                PLAY(26, 127)
            }
            p = (Puff *)add_task(t, step_060906F0);
            p->at[0] = t->parent->at[0] + ram_060B6660[t->picture];
            p->at[1] = 0;
            p->at[2] = t->parent->at[2];
            p = (Puff *)add_task(t, step_060906F0);
            p->at[0] = t->parent->at[0] + ram_060B6660[t->picture];
            p->at[1] = 0;
            p->at[2] = t->parent->at[2] - 1280;
            p = (Puff *)add_task(t, step_060906F0);
            p->at[0] = t->parent->at[0] + ram_060B6660[t->picture];
            p->at[1] = 0;
            p->at[2] = t->parent->at[2] + 1280;
            if (++t->picture >= 20) t->picture = 0;
        }
        if (t->left <= 0) {
            p = (Puff *)add_task(t, step_06090818);
            p->at[0] = t->parent->at[0];
            p->at[1] = t->parent->at[1];
            p->at[2] = t->parent->at[2];
            t->left = 9;
        }
        break;
    case 3:
        STOP(16)
        t->now.is_there = 1;
        t->routine = 0;
        break;
    }
}
