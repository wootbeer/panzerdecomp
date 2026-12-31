/* The first episode's boss: its parts, drawn and hit one by one, and what it drops or sends out. */
#include "boss.h"

#pragma inline(harms)
static void harms(Body *b, int how, int power, long *from)
{
    b->place.c = how;
    b->place.d = power;
    if (from) {
        b->place.at[0] = from[0];
        b->place.at[1] = from[1];
        b->place.at[2] = from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
}

#pragma inline(can_hit)
static void can_hit(Body *b, int kind, int power, long *from)
{
    int how;

    if (kind == 0) how = 4;
    if (kind == 1) how = 6;
    if (kind == 2) how = 8;
    b->place.c = how;
    b->place.d = power;
    if (from) {
        b->place.at[0] = from[0];
        b->place.at[1] = from[1];
        b->place.at[2] = from[2];
    } else {
        b->place.at[0] = 0;
        b->place.at[1] = 0;
        b->place.at[2] = 0;
    }
}

/* one of the things it drops: it is seen on the boss first, then it falls and springs up again once */
void step_06099658(Mark *t)
{
    Way *w = &ram_0607CF48;

    if (w->now > 228) {
        t->routine = 0;
        return;
    }
    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->step++;
    case 1:
        t->now = 3;
        draw_060998D2(t, t->parent->parent->marks[t->which]);
        t->step++;
        break;
    case 2:
        t->now = 2;
        draw_060998D2(t, t->parent->parent->marks[t->which]);
        t->now = t->which;
        t->step++;
        break;
    case 3:
        if (t->body.is_hit) t->step++;
        t->now = t->now + 1 & 1;
        draw_060998D2(t, t->parent->parent->marks[t->which]);
        break;
    case 4:
        t->now = 2;
        draw_060998D2(t, t->parent->parent->marks[t->which]);
        t->step++;
        break;
    case 5:
        t->now = 3;
        draw_060998D2(t, t->parent->parent->marks[t->which]);
        t->step++;
        break;
    case 6:
        t->motion.at[0] = t->parent->parent->marks[t->which][0];
        t->motion.at[1] = t->parent->parent->marks[t->which][1];
        t->motion.at[2] = t->parent->parent->marks[t->which][2];
        t->motion.speed[0] = 0;
        t->motion.speed[1] = 0;
        t->motion.speed[2] = w->speed;
        t->motion.pull[0] = 0;
        t->motion.pull[1] = -6;
        t->motion.pull[2] = 0;
        t->step++;
        t->now = 4;
    case 7:
        t->motion.speed[0] += t->motion.pull[0];
        t->motion.speed[1] += t->motion.pull[1];
        t->motion.speed[2] += t->motion.pull[2];
        t->motion.at[0] += t->motion.speed[0];
        t->motion.at[1] += t->motion.speed[1];
        t->motion.at[2] += t->motion.speed[2];
        draw_060998D2(t, t->motion.at);
        if (t->motion.at[1] <= 0) t->step = ++t->times >= 2 ? t->step + 1 : 1;
        break;
    case 8:
        t->routine = 0;
        break;
    }
}

void draw_060998D2(Mark *t, long *at)
{
    long seen[3];

    push_matrix();
    translate_top(at);
    {
        Matrix *m = top_matrix;

        seen[0] = (*m)[9];
        seen[1] = (*m)[10];
        seen[2] = (*m)[11];
    }
    add_to_layer(&t->body, seen);
    can_hit(&t->body, 0, 0, 0);
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_sphere(&t->body, seen, 230);
    draw_0601D4E8(&ram_060B7EA0[t->now], 4096, 136, 0xf084, 0);
    pop_matrix();
}

/* one of the three that step_060976D4 sends out: each flies its own way until it is hit often enough */
void step_0609999C(Launched *t)
{
    long seen[3], from[3], to[3], unused[3];
    Motion *m = &t->motion;
    volatile int is_hit;

    switch (t->step) {
    case 0:
        t->body.place.group = 2;
        add_child(0, &t->body);
        t->life = 45;
        t->step++;
    case 1:
        is_hit = 0;
        if (t->body.is_hit) {
            switch (t->body.hit.group) {
            case 0:
                t->life = 0;
                break;
            case 1:
                switch (t->body.hit.c) {
                case 0:
                    t->life += -6;
                    break;
                case 6:
                    t->life += -30;
                    break;
                }
                break;
            }
            if (t->life <= 0) t->step++;
            is_hit = 1;
        }
        switch (t->which) {
        case 0:
            fly_06099C70(t);
            break;
        case 1:
            fly_06099F7E(t);
            break;
        case 2:
            fly_0609A28A(t);
            break;
        }
        push_matrix();
        translate_top(m->at);
        rotate_top_zxy(t->angle);
        {
            Matrix *volatile top = top_matrix;

            SEEN(seen)
            add_to_layer(&t->body, seen);
            transform_0601F2BC(ram_060B7ED4, from, top);
            transform_0601F2BC(ram_060B7EE0, to, top);
        }
        harms(&t->body, 2, 30, m->speed);
        t->body.is_hit = 0;
        t->body.tests = 1;
        set_box(&t->body, from, to, 512);
        if (is_hit == 1) draw_0609BB40(1);
        else draw_0609BB40(0);
        pop_matrix();
        show_on_radar(m->at, 373);
        break;
    case 2:
        STOP(16)
        PLAY(19, 127)
        push_matrix();
        translate_top(m->at);
        rotate_top_zxy(t->angle);
        transform_0601F2BC(ram_060B7EE0, to, top_matrix);
        transform_0601F224(to, m->at, ram_0607FD10);
        pop_matrix();
        m->at[0] += 768;
        m->at[2] += 768;
        add_06090D54(t, m->at);
        t->wait = 60;
        t->step++;
    case 3:
        if (--t->wait <= 0) t->routine = 0;
        break;
    }
}

/* they fall, then each takes its own curve, and turns to the dragon at last */
void fly_06099C70(Launched *t)
{
    Motion *m = &t->motion;
    long there[3];
    short turn[4];
    int d;
    Puff *p;

    switch (t->stage) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 0;
        m->pull[1] = -6;
        m->pull[2] = 0;
        t->stage++;
    case 1:
        if (m->at[1] < 768) t->stage++;
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        m->at[2] += ram_0607CF48.speed;
        break;
    case 2:
        t->left = 54;
        PLAY(16, 127)
        m->speed[0] = 0x238e3;
        m->pull[0] = -4270;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = 0x2097b;
        m->pull[2] = -3146;
        t->stage++;
    case 3:
        if (--t->left <= 0) t->stage++;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] + 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] - 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        MOVE(m)
        angles_of(m->speed, t->angle);
        m->at[2] += ram_0607CF48.speed;
        break;
    case 4:
        STOP(16)
        aim_0601BF1C(m->at, 256, m->speed);
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        there[0] = ram_0607FB70[0] - m->at[0];
        there[1] = ram_0607FB70[1] - m->at[1];
        there[2] = ram_0607FB70[2] - m->at[2];
        angles_of(there, turn);
        TURN_TO(t->angle[1], turn[1], 45)
        break;
    }
}

void fly_06099F7E(Launched *t)
{
    Motion *m = &t->motion;
    long there[3];
    short turn[4];
    int d;
    Puff *p;

    switch (t->stage) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 0;
        m->pull[1] = -6;
        m->pull[2] = 0;
        t->stage++;
    case 1:
        if (m->at[1] < 768) t->stage++;
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        m->at[2] += ram_0607CF48.speed;
        break;
    case 2:
        t->left = 52;
        PLAY(16, 127)
        m->speed[0] = 0x2b13b;
        m->pull[0] = -5089;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = 0x1ec4e;
        m->pull[2] = -3150;
        t->stage++;
    case 3:
        if (--t->left <= 0) t->stage++;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] + 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] - 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        MOVE(m)
        angles_of(m->speed, t->angle);
        m->at[2] += ram_0607CF48.speed;
        break;
    case 4:
        STOP(16)
        aim_0601BF1C(m->at, 256, m->speed);
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        there[0] = ram_0607FB70[0] - m->at[0];
        there[1] = ram_0607FB70[1] - m->at[1];
        there[2] = ram_0607FB70[2] - m->at[2];
        angles_of(there, turn);
        TURN_TO(t->angle[1], turn[1], 45)
        break;
    }
}

void fly_0609A28A(Launched *t)
{
    Motion *m = &t->motion;
    long there[3];
    short turn[4];
    int d;
    Puff *p;

    switch (t->stage) {
    case 0:
        m->speed[0] = 0;
        m->speed[1] = 0;
        m->speed[2] = 0;
        m->pull[0] = 0;
        m->pull[1] = -6;
        m->pull[2] = 0;
        t->stage++;
    case 1:
        if (m->at[1] < 768) t->stage++;
        m->speed[0] += m->pull[0];
        m->speed[1] += m->pull[1];
        m->speed[2] += m->pull[2];
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        m->at[2] += ram_0607CF48.speed;
        break;
    case 2:
        t->left = 56;
        PLAY(16, 127)
        m->speed[0] = 0x22492;
        m->pull[0] = -3761;
        m->speed[1] = 0;
        m->pull[1] = 0;
        m->speed[2] = 0x28000;
        m->pull[2] = -3761;
        t->stage++;
    case 3:
        if (--t->left <= 0) t->stage++;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] + 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = m->at[0] - 768;
        p->at[1] = 0;
        p->at[2] = m->at[2] - 512;
        MOVE(m)
        angles_of(m->speed, t->angle);
        m->at[2] += ram_0607CF48.speed;
        break;
    case 4:
        STOP(16)
        aim_0601BF1C(m->at, 256, m->speed);
        m->at[0] += m->speed[0];
        m->at[1] += m->speed[1];
        m->at[2] += m->speed[2];
        there[0] = ram_0607FB70[0] - m->at[0];
        there[1] = ram_0607FB70[1] - m->at[1];
        there[2] = ram_0607FB70[2] - m->at[2];
        angles_of(there, turn);
        TURN_TO(t->angle[1], turn[1], 45)
        break;
    }
}

/* the whole boss; near the ground it raises water, which can be heard */
void draw_0609A594(Boss *t)
{
    long seen[3];
    Matrix *volatile top;
    Puff *p;
    int i;

    draw_0609A838(t);
    push_matrix();
    draw_0609AA2C(t);
    top = top_matrix;
    for (i = 0; i < 8; i++) {
        transform_0601F2BC(ram_060B7EEC[(char)i], seen, top);
        transform_0601F224(seen, t->parent->marks[(char)i], ram_0607FD10);
    }
    push_matrix();
    draw_0609AD40((Turrets *)t);
    pop_matrix();
    push_matrix();
    draw_0609AEC8((Turrets *)t);
    pop_matrix();
    pop_matrix();
    draw_0609B040(t);
    push_matrix();
    draw_0609B4D4(t);
    pop_matrix();
    push_matrix();
    draw_0609B97C(t);
    pop_matrix();
    if (++t->unknown_64 >= 40) t->unknown_64 = 0;
    if (t->now.is_smoking == 1 && t->parent->at[1] < 0x1e00) {
        if (t->beat == 0) PLAY(16, 127)
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = t->parent->at[0] + ram_060B7F4C[t->picture];
        p->at[1] = 0;
        p->at[2] = t->parent->at[2];
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = t->parent->at[0] + ram_060B7F4C[t->picture];
        p->at[1] = 0;
        p->at[2] = t->parent->at[2] - 1280;
        p = (Puff *)add_task(t, step_060906F0);
        p->at[0] = t->parent->at[0] + ram_060B7F4C[t->picture];
        p->at[1] = 0;
        p->at[2] = t->parent->at[2] + 1280;
        if (++t->picture >= 20) t->picture = 0;
        if (++t->beat >= 80) t->beat = 0;
    } else if (t->beat != 0) {
        STOP(16)
        if (t->beat < 79) t->beat++;
        else t->beat = 0;
    }
    if (t->now.is_turning == 1 && t->turn < 159) t->turn++;
}

/* the body with what can be hit of it: 13 spheres */
void draw_0609A838(Boss *t)
{
    long seen[3];
    Matrix *m;
    Model *o;
    int i;

    if (t->now.is_turning == 1) {
        rotate_top_z(((short *)0x288278)[t->turn]);
        rotate_top_y((short)(((short *)0x288138)[t->turn] - 2048));
        rotate_top_x(((short *)0x287ff8)[t->turn]);
    }
    m = top_matrix;
    transform_0601F2BC(SPHERES[0].at, seen, m);
    add_to_layer(t->parent->bodies[0], seen);
    can_hit(t->parent->bodies[0], 1, 30, 0);
    t->parent->bodies[0]->is_hit = 0;
    t->parent->bodies[0]->tests = 1;
    set_sphere(t->parent->bodies[0], seen, SPHERES[0].size);
    i = 1;
    do {
        transform_0601F2BC(SPHERES[i].at, seen, m);
        can_hit(t->parent->bodies[i], 1, 30, 0);
        t->parent->bodies[i]->is_hit = 0;
        t->parent->bodies[i]->tests = 1;
        set_sphere(t->parent->bodies[i], seen, SPHERES[i].size);
        i++;
    } while (i < 13);
    transform_0601F224(seen, t->a.at, ram_0607FD10);
    if (t->a.is_shown == 1) add_target(t, t->a.at, (long *)&t->a.can_be_shot, 0, seen);
    o = (Model *)0x28211c;
    if (is_in_view(o->width, o->depth)) {
        if (t->a.is_hit == 1) share_06023408(*(void **)0x2846d0, 0xffff);
        else share_06023208(o->shape);
    }
}

/* the part that is always moving, by tables of 80 steps, or by others while it turns; 24 more spheres can be hit, and two places aimed at */
void draw_0609AA2C(Boss *t)
{
    long seen[3], from[3];
    Matrix *volatile top;
    Model *o;
    int i;

    if (t->now.is_turning == 1) {
        translate_top_x(((long *)0x286d38)[t->turn]);
        translate_top_y(((long *)0x286fb8)[t->turn]);
        translate_top_z(((long *)0x287238)[t->turn]);
        rotate_top_z(((short *)0x287738)[t->turn]);
        rotate_top_y(((short *)0x2875f8)[t->turn]);
        rotate_top_x(((short *)0x2874b8)[t->turn]);
    } else {
        translate_top_x(((long *)0x285c10)[t->beat]);
        translate_top_y(((long *)0x285d50)[t->beat]);
        translate_top_z(((long *)0x285e90)[t->beat]);
        rotate_top_z(((short *)0x286110)[t->beat]);
        rotate_top_y(((short *)0x286070)[t->beat]);
        rotate_top_x(((short *)0x285fd0)[t->beat]);
    }
    top = top_matrix;
    i = 0;
    do {
        transform_0601F2BC(MORE_SPHERES[i].at, seen, top);
        can_hit(t->parent->more_bodies[i], 1, 30, 0);
        t->parent->more_bodies[i]->is_hit = 0;
        t->parent->more_bodies[i]->tests = 1;
        set_sphere(t->parent->more_bodies[i], seen, MORE_SPHERES[i].size);
        i++;
    } while (i < 24);
    transform_0601F224(seen, t->b.at, ram_0607FD10);
    if (t->b.is_shown == 1) {
        from[0] = MORE_SPHERES[0].at[0];
        from[1] = MORE_SPHERES[0].at[1];
        from[2] = MORE_SPHERES[0].at[2] + 512;
        transform_0601F2BC(from, seen, top);
        transform_0601F224(seen, t->to_shoot_at[0], ram_0607FD10);
        add_target(t, t->to_shoot_at[0], (long *)&t->can_be_shot[0], 0, seen);
        from[0] = MORE_SPHERES[0].at[0];
        from[1] = MORE_SPHERES[0].at[1];
        from[2] = MORE_SPHERES[0].at[2] - 512;
        transform_0601F2BC(from, seen, top);
        transform_0601F224(seen, t->to_shoot_at[1], ram_0607FD10);
        add_target(t, t->to_shoot_at[1], (long *)&t->can_be_shot[1], 0, seen);
    }
    o = (Model *)0x282148;
    if (is_in_view(o->width, o->depth)) {
        if (t->b.is_hit == 1) share_06023408(*(void **)0x2846fc, 0xffff);
        else share_06023208(o->shape);
    }
    t->b.is_hit = 0;
}

void draw_0609AD40(Turrets *t)
{
    Model *m = (Model *)0x282174;
    long seen[3];

    translate_top_y(m->at[1]);
    translate_top_z(m->at[2]);
    rotate_top_y(t->angle_a);
    transform_0601F2BC((long *)0x289190, seen, top_matrix);
    transform_0601F224(seen, t->place_a, ram_0607FD10);
    if (t->life_a > 0) {
        can_hit(t->parent->a, 1, 30, 0);
        t->parent->a->is_hit = 0;
        t->parent->a->tests = 1;
        set_sphere(t->parent->a, seen, ((long *)0x289190)[3]);
        if (t->a.is_shown == 1) add_target(t, t->place_a, &t->can_be_shot_a, 0, seen);
        if (is_in_view(m->width, m->depth)) {
            if (t->a.is_hit) share_06023408(*(void **)0x284728, 0xffff);
            else share_06023208(m->shape);
        }
        t->a.is_hit = 0;
    } else {
        can_hit(t->parent->a, 1, 0, 0);
        t->parent->a->is_hit = 0;
        t->parent->a->tests = 1;
        set_sphere(t->parent->a, (long *)0x2891e0, 0);
    }
}

void draw_0609AEC8(Turrets *t)
{
    Model *m = (Model *)0x2821a0;
    long seen[3];

    translate_top_y(m->at[1]);
    translate_top_z(m->at[2]);
    rotate_top_y(t->angle_b);
    transform_0601F2BC((long *)0x2891a0, seen, top_matrix);
    transform_0601F224(seen, t->place_b, ram_0607FD10);
    if (t->life_b > 0) {
        can_hit(t->parent->b, 1, 30, 0);
        t->parent->b->is_hit = 0;
        t->parent->b->tests = 1;
        set_sphere(t->parent->b, seen, ((long *)0x2891a0)[3]);
        if (t->b.is_shown == 1) add_target(t, t->place_b, &t->can_be_shot_b, 0, seen);
        if (is_in_view(m->width, m->depth)) {
            if (t->b.is_hit == 1) share_06023408(*(void **)0x284754, 0xffff);
            else share_06023208(m->shape);
        }
        t->b.is_hit = 0;
    } else {
        can_hit(t->parent->b, 1, 0, 0);
        t->parent->b->is_hit = 0;
        t->parent->b->tests = 1;
        set_sphere(t->parent->b, (long *)0x2891e0, 0);
    }
}
