/* 06090D18: what the boss of the fourth episode does in turn: along a way of its own, frame for frame, it throws with the left hand, with the right or with both, or a side of five comes loose and goes out and back */
#include "collide.h"
#include "task.h"
#include "enemy.h"
#include "jointed.h"
typedef struct { TASK Task *parent; long unknown_14[2], at[3], by[3], unknown_34[12], speed; } Thrown;
extern short ram_0607FB08;              /* the dragon's life */
extern long ram_00280924[], ram_00280D34[], ram_00281144[];         /* the ways, frame for frame: to where, and how it's turned */
extern short ram_00281554[], ram_0028175C[], ram_00281964[];
extern long ram_0028381C[], ram_00283C2C[], ram_0028403C[];
extern short ram_0028444C[], ram_00284654[], ram_0028485C[];
extern long ram_00281D1C[], ram_002822BC[], ram_0028285C[];
extern short ram_00282DFC[], ram_002830CC[], ram_0028339C[];
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void draw_06098E9C(Jointed *t, short frame), draw_0609ACB0(Jointed *t, short frame), draw_0609B3C8(Jointed *t, short frame), draw_0609BAC8(Jointed *t, short frame),
    draw_0609C26C(Jointed *t, short frame), draw_0609C9E0(Jointed *t, short frame), draw_0609DDD4(Jointed *t, short frame);
void swing_0609ED50(Jointed *t), swing_0609EE94(Jointed *t);
void lose_parts_060969A2(Jointed *t);
int aim_06096BF6(long *from, long speed, long *by);
void step_06096F64(Task *t);
void choose_06090B62(Jointed *t), step_06095B58(Jointed *t), step_06093E44(Jointed *t), step_06094014(Jointed *t);

/* with the dragon down, nothing of it can be shot any more */
#define END_ALL \
    if (ram_0607FB08 < 0) { \
        for (i = 0; i < 7; i++) t->can_be_shot[i] |= 2; \
    }

#define PLACE(x, y, z, ax, ay, az) \
    push_matrix(); \
    translate_top(t->at); \
    rotate_top_y(0x400); \
    translate_top_x(x[t->now]); \
    translate_top_y(y[t->now]); \
    translate_top_z(z[t->now]); \
    rotate_top_z(az[t->now]); \
    rotate_top_y(ay[t->now]); \
    rotate_top_x(ax[t->now]);

#define ON(WAY) PLACE WAY

/* on from here, out of the way */
#define FROM(x, y, z, ax, ay, az) \
    t->from[0] = x[t->now]; \
    t->from[1] = y[t->now]; \
    t->from[2] = z[t->now]; \
    t->turned[0] = ax[t->now]; \
    t->turned[1] = ay[t->now]; \
    t->turned[2] = az[t->now];

/* without a hand it turns round, and begins anew */
#define LEAVE(WAY, draw) \
    if (t->hit_b == 1 || t->hit_c == 1) { \
        t->act = 0; \
        FROM WAY \
        t->after = draw; \
        t->routine = (TaskRoutine)step_06095B58; \
        t->step = 0; \
        break; \
    }

#define BEGIN \
    t->now = 0; \
    t->frame = 0; \
    t->time = 0; \
    t->unknown_70 = 0; \
    t->step++;

#define HEIGHT w->at[1] = t->away[1] + ram_0607FB70[1];

/* something shot it there: it closes, and comes back here */
#define CLOSE(WAY, this, close) \
    if (t->can_be_shot[1] & 8) { \
        t->step_after = t->step; \
        t->after = (void (*)(Jointed *, short))this; \
        FROM WAY \
        t->routine = (TaskRoutine)close; \
        t->step = 0; \
        break; \
    }

#define THROW(target) { \
    Thrown *p = (Thrown *)add_task(t, step_06096F64); \
 \
    p->at[0] = target[0]; \
    p->at[1] = target[1]; \
    p->at[2] = target[2]; \
    p->speed = 0x380; \
}

/* one hand throws three times, at three places of the way */
#define ONE_HAND(WAY, this, close, draw, target) \
    Flying *w = (Flying *)t->at; \
    int i; \
 \
    switch (t->step) { \
    case 0: \
        BEGIN \
    case 1: \
        HEIGHT \
        PLACE WAY \
        draw_06098E9C(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY, draw_06098E9C) \
        CLOSE(WAY, this, close) \
        if (++t->now >= 260) { \
            t->routine = (TaskRoutine)choose_06090B62; \
            t->step = 0; \
            break; \
        } \
        if (t->now == 80) { \
            PLAY(16, 127) \
            t->step_after = 1; \
            t->step++; \
            break; \
        } \
        if (t->now == 180) { \
            PLAY(16, 127) \
            t->step_after = 1; \
            t->step++; \
        } else if (t->now == 235) { \
            PLAY(16, 127) \
            t->step_after = 1; \
            t->step = 5; \
        } \
        break; \
    case 2: \
        HEIGHT \
        PLACE WAY \
        draw(t, t->frame); \
        pop_matrix(); \
        if (++t->frame >= 10) { \
            t->frame = 9; \
            t->step++; \
        } \
        lose_parts_060969A2(t); \
        LEAVE(WAY, draw) \
        t->now++; \
        break; \
    case 3: \
        HEIGHT \
        PLACE WAY \
        draw(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY, draw) \
        t->now++; \
        if (++t->unknown_70 >= 4) { \
            PLAY(15, 127) \
            THROW(target) \
            t->unknown_70 = 0; \
            if (++t->time >= 3) { \
                t->time = 0; \
                t->step++; \
            } \
        } \
        break; \
    case 4: \
        HEIGHT \
        PLACE WAY \
        draw(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY, draw) \
        t->now++; \
        if (--t->frame < 0) { \
            t->frame = 0; \
            t->step = t->step_after; \
        } \
        break; \
    case 5: \
        HEIGHT \
        PLACE WAY \
        draw_0609DDD4(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY, draw_0609DDD4) \
        t->now++; \
        if (++t->frame >= 25) { \
            t->routine = (TaskRoutine)choose_06090B62; \
            t->step = 0; \
        } \
        break; \
    } \
    END_ALL

#define WAY_1 (ram_00280924, ram_00280D34, ram_00281144, ram_00281554, ram_0028175C, ram_00281964)
#define WAY_2 (ram_0028381C, ram_00283C2C, ram_0028403C, ram_0028444C, ram_00284654, ram_0028485C)
#define WAY_3 (ram_00281D1C, ram_002822BC, ram_0028285C, ram_00282DFC, ram_002830CC, ram_0028339C)

void throw_06090D18(Jointed *t)
{
    ONE_HAND(WAY_1, throw_06090D18, step_06094014, draw_0609ACB0, t->target_a)
}

void throw_06091726(Jointed *t)
{
    ONE_HAND(WAY_1, throw_06091726, step_06093E44, draw_0609B3C8, t->target_b)
}

/* both hands throw, eight times */
void throw_0609213A(Jointed *t)
{
    Flying *w = (Flying *)t->at;
    int i;

    switch (t->step) {
    case 0:
        BEGIN
    case 1:
        HEIGHT
        ON(WAY_2)
        draw_06098E9C(t, t->frame);
        pop_matrix();
        lose_parts_060969A2(t);
        LEAVE(WAY_2, draw_06098E9C)
        CLOSE(WAY_2, throw_0609213A, step_06093E44)
        t->now++;
        if (t->now == 35) {
            PLAY(16, 127)
            t->step_after = 1;
            t->step = 5;
        } else if (t->now == 115) {
            PLAY(16, 127)
            t->step_after = 1;
            t->step++;
        }
        if (t->now >= 260) {
            t->routine = (TaskRoutine)choose_06090B62;
            t->step = 0;
        }
        break;
    case 2:
        HEIGHT
        ON(WAY_2)
        draw_0609BAC8(t, t->frame);
        pop_matrix();
        lose_parts_060969A2(t);
        LEAVE(WAY_2, draw_0609BAC8)
        t->now++;
        if (++t->frame >= 20) {
            t->frame = 19;
            t->step++;
        }
        break;
    case 3:
        HEIGHT
        ON(WAY_2)
        draw_0609BAC8(t, t->frame);
        pop_matrix();
        lose_parts_060969A2(t);
        LEAVE(WAY_2, draw_0609BAC8)
        t->now++;
        if (++t->unknown_70 >= 4) {
            PLAY(15, 127)
            THROW(t->target_a)
            THROW(t->target_b)
            t->unknown_70 = 0;
            if (++t->time >= 8) {
                t->time = 0;
                t->step++;
            }
        }
        break;
    case 4:
        HEIGHT
        ON(WAY_2)
        draw_0609BAC8(t, t->frame);
        pop_matrix();
        lose_parts_060969A2(t);
        LEAVE(WAY_2, draw_0609BAC8)
        t->now++;
        if (--t->frame < 0) {
            t->frame = 0;
            t->step = t->step_after;
        }
        break;
    case 5:
        HEIGHT
        ON(WAY_2)
        draw_0609DDD4(t, t->frame);
        pop_matrix();
        lose_parts_060969A2(t);
        LEAVE(WAY_2, draw_0609DDD4)
        t->now++;
        if (++t->frame >= 25) {
            t->frame = 0;
            t->step = t->step_after;
        }
        break;
    }
    END_ALL
}

#define PLACE_SIDE(swing) \
    push_matrix(); \
    translate_top(t->side.at); \
    rotate_top_y(0x400); \
    rotate_top_z(ram_0028339C[t->now]); \
    rotate_top_y(ram_002830CC[t->now]); \
    rotate_top_x(ram_00282DFC[t->now]); \
    swing(t); \
    pop_matrix();

/* a side comes loose, goes out to the dragon, and back to its place; twice on the way */
#define SIDE(this, draw, is_there, a, b, swing) \
    Flying *w = (Flying *)t->at; \
    int i; \
 \
    switch (t->step) { \
    case 0: \
        BEGIN \
    case 1: \
        HEIGHT \
        ON(WAY_3) \
        draw_06098E9C(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY_3, draw_06098E9C) \
        CLOSE(WAY_3, this, step_06094014) \
        t->now++; \
        if (t->now == 100) { \
            t->now = 150; \
            t->step_after = 1; \
            t->step++; \
        } else if (t->now == 230) { \
            t->now = 275; \
            t->step_after = 1; \
            t->step++; \
        } \
        if (t->now >= 360) { \
            t->routine = (TaskRoutine)choose_06090B62; \
            t->step = 0; \
        } \
        break; \
    case 2: \
        HEIGHT \
        ON(WAY_3) \
        draw(t, t->frame); \
        pop_matrix(); \
        lose_parts_060969A2(t); \
        LEAVE(WAY_3, draw) \
        if (++t->frame >= 15) { \
            t->side.at[0] = t->seen_end[0]; \
            t->side.at[1] = t->seen_end[1]; \
            t->side.at[2] = t->seen_end[2]; \
            t->side.from_dragon[1] = t->side.at[1] - ram_0607FB70[1]; \
            aim_06096BF6(t->side.at, 0x600, t->side.step); \
            t->frame = 14; \
            t->is_there = 0; \
            t->can_be_shot[a] |= 2; \
            t->can_be_shot[b] |= 2; \
            PLAY(17, 127) \
            t->step++; \
        } \
        break; \
    case 3: \
        HEIGHT \
        t->side.at[0] += t->side.step[0]; \
        t->side.at[2] += t->side.step[2]; \
        t->side.from_dragon[1] += t->side.step[1]; \
        t->side.at[1] = t->side.from_dragon[1] + ram_0607FB70[1]; \
        t->unknown_70++; \
        ON(WAY_3) \
        draw(t, t->frame); \
        pop_matrix(); \
        PLACE_SIDE(swing) \
        if (t->side.at[1] <= ram_0607FB70[1] - 0x6400) { \
            t->side.step[0] = -t->side.step[0]; \
            t->side.step[1] = -t->side.step[1]; \
            t->side.step[2] = -t->side.step[2]; \
            t->step++; \
        } \
        break; \
    case 4: \
        HEIGHT \
        t->side.at[1] = t->side.from_dragon[1] + ram_0607FB70[1]; \
        t->side.at[0] += t->side.step[0]; \
        t->side.at[2] += t->side.step[2]; \
        t->side.from_dragon[1] += t->side.step[1]; \
        ON(WAY_3) \
        draw(t, t->frame); \
        pop_matrix(); \
        PLACE_SIDE(swing) \
        if (--t->unknown_70 <= 0) { \
            PLAY(18, 127) \
            t->is_there = 1; \
            t->can_be_shot[a] = 1; \
            t->can_be_shot[b] = 1; \
            t->step++; \
        } \
        break; \
    case 5: \
        HEIGHT \
        ON(WAY_3) \
        draw(t, t->frame);              /* (and the matrix stays) */ \
        lose_parts_060969A2(t); \
        LEAVE(WAY_3, draw) \
        if (--t->frame < 0) { \
            t->frame = 0; \
            t->step = t->step_after; \
        } \
        break; \
    } \
    END_ALL

void swing_06092B04(Jointed *t)
{
    SIDE(swing_06092B04, draw_0609C26C, is_d, 2, 3, swing_0609ED50)
}

void swing_060934A4(Jointed *t)
{
    SIDE(swing_060934A4, draw_0609C9E0, is_e, 4, 5, swing_0609EE94)
}
