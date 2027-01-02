/* 060AC214: how the things that stand and fly in the third episode go: each has a few stages, and in each a speed and how long it lasts */
#include "task.h"
#include "drawing.h"
#include "enemy.h"
#include "collide.h"
typedef struct {
    TASK
    Task *parent;
    char unknown_14[36];
    long place[3], speed[3];    /* 38, 44 */
    char unknown_50[32];
    short angle[3];             /* 70 */
} Large;
typedef struct { long at[3], speed[3], unknown_18[4], pull[3]; } Course;
typedef struct Flying {
    TASK
    Large *parent;
    void *stand;
    long phase, left;           /* 18 */
    Course course;              /* 20 */
    long unknown_54;
    short angle[3];             /* 58 */
    short unknown_5e;
    Body body;                  /* 60 */
    short can_be_shot, when;    /* E0 */
    void (*go)(struct Flying *t);       /* E4 */
} Flying;
extern long ram_0607FB7C[], ram_0607FB70[];
char aim_0601BF1C(long *from, long speed, long *to);
void go_060ACA70(Flying *t);
void go_060ACE2E(Flying *t);
void go_060AD068(Flying *t);
void go_060AD146(Flying *t);
#define WAIT if (--t->left <= 0) t->phase++;
#define THEN(what) if (--t->left <= 0) { t->phase = 0; t->go = what; }
#define GO ADD(m->at, m->speed)
#define FASTER ADD(m->speed, m->pull)
#define SPEED(x, y, z) { m->speed[0] = x; m->speed[1] = y; m->speed[2] = z; }
#define PULL(x, y, z) { m->pull[0] = x; m->pull[1] = y; m->pull[2] = z; }
/* when what sent them is gone they only go along with the view */
#define ALONE \
    if (p->routine == 0) { \
        ADD(m->at, ram_0607FB7C) \
        return; \
    }

void go_060AC214(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 36;
        SPEED(0, 0, ram_0607FB7C[2])
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 73;
        m->speed[0] = 175;
        t->phase++;
    case 3:
        WAIT
        GO
        t->angle[2] += 4;
        break;
    case 4:
        t->left = 73;
        m->speed[0] = 297;
        t->phase++;
    case 5:
        GO
        t->angle[2] += 4;
        break;
    }
}

void go_060AC2F8(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 73;
        SPEED(-175, 0, ram_0607FB7C[2])
        t->phase++;
    case 1:
        WAIT
        GO
        t->angle[2] += 4;
        break;
    case 2:
        t->left = 36;
        m->speed[0] = -298;
        t->phase++;
    case 3:
        WAIT
        GO
        t->angle[2] += 17;
        break;
    case 4:
        t->left = 36;
        m->speed[0] = 699;
        t->phase++;
    case 5:
        WAIT
        GO
        t->angle[2] -= 5;
        break;
    case 6:
        t->left = 73;
        m->speed[0] = 350;
        t->phase++;
    case 7:
        GO
        t->angle[2] -= 5;
        break;
    }
}

void go_060AC43C(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 109;
        SPEED(-221, 0, ram_0607FB7C[2])
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 36;
        m->speed[0] = 699;
        t->phase++;
    case 3:
        GO
        break;
    }
}

void go_060AC4C6(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 109;
        SPEED(-233, 0, ram_0607FB7C[2])
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 73;
        m->speed[0] = 525;
        t->phase++;
    case 3:
        GO
        break;
    }
}

void go_060AC558(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 73;
        SPEED(-175, 0, ram_0607FB7C[2])
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 73;
        m->speed[0] = 0;
        t->phase++;
    case 3:
        WAIT
        GO
        break;
    case 4:
        t->left = 36;
        m->speed[0] = 350;
        t->phase++;
    case 5:
        WAIT
        GO
        break;
    case 6:
        t->left = 36;
        m->speed[0] = 1399;
        m->speed[2] = ram_0607FB7C[2] - 209;
        t->phase++;
    case 7:
        GO
        break;
    }
}

void go_060AC66E(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 73;
        SPEED(-175, 0, ram_0607FB7C[2] - 104)
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 146;
        m->speed[0] = 262;
        m->speed[2] = ram_0607FB7C[2];
        t->phase++;
    case 3:
        GO
        break;
    }
}

void go_060AC70A(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 109;
        SPEED(-699, 0, ram_0607FB7C[2] - 163)
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 109;
        m->speed[0] = 116;
        m->speed[2] = ram_0607FB7C[2] + 69;
        t->phase++;
    case 3:
        GO
        break;
    }
}

void go_060AC7A8(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 109;
        SPEED(116, 64, -699)
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        t->left = 146;
        m->speed[0] = 0;
        m->speed[1] = -64;
        t->phase++;
    case 3:
        WAIT
        GO
        break;
    case 4:
        t->left = 109;
        m->speed[0] = 163;
        m->speed[1] = 89;
        t->phase++;
    case 5:
        WAIT
        GO
        break;
    case 6:
        t->left = 73;
        m->speed[0] = 210;
        m->speed[1] = -38;
        t->phase++;
    case 7:
        WAIT
        GO
        break;
    case 8:
        t->left = 18;
        m->speed[0] = -699;
        m->speed[1] = 0;
        t->phase++;
    case 9:
        WAIT
        GO
        break;
    case 10:
        t->left = 164;
        m->speed[0] = -31;
        m->speed[1] = 64;
        t->phase++;
    case 11:
        WAIT
        GO
        break;
    case 12:
        t->left = 36;
        m->speed[0] = 979;
        m->speed[1] = -192;
        t->phase++;
    case 13:
        GO
        break;
    }
}

/* out of the large one's side, and then to where its ring is */
void go_060AC990(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    switch (t->phase) {
    case 0:
        t->left = 30;
        SPEED(p->speed[0] - 51, p->speed[1] - 38, p->speed[2])
        t->angle[1] = p->angle[1];
        t->phase++;
    case 1:
        WAIT
        GO
        break;
    case 2:
        m->speed[0] = 0;
        m->speed[1] = 0;
        t->phase++;
    case 3:
        WAIT
        GO
        break;
    case 4:
        t->left = 30;
        t->phase++;
    case 5:
        THEN(go_060AD068)
    }
}

/* round the large one */
void go_060ACA70(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    if (p->routine == 0) {
        ADD(m->at, ram_0607FB7C)
    } else switch (t->phase) {
    case 0:
        t->left = 30;
        SPEED(0, 0, -341)
        t->angle[1] = 2048;
        t->phase++;
    case 1:
        WAIT
        GO
        ADD(m->at, p->speed)
        if (m->at[2] - ram_0607FB70[2] > -8960 && m->at[2] - ram_0607FB70[2] < -5120) {
            t->phase = 0;
            t->go = go_060AD146;
        }
        break;
    case 2:
        t->left = 32;
        SPEED(0, 0, -480)
        PULL(15, 0, 15)
        t->angle[1] = 2048;
        t->phase++;
    case 3:
        WAIT
        FASTER
        GO
        ADD(m->at, p->speed)
        t->angle[1] -= 32;
        break;
    case 4:
        t->left = 32;
        SPEED(480, 0, 0)
        PULL(-15, 0, 15)
        t->angle[1] = 1024;
        t->phase++;
    case 5:
        WAIT
        FASTER
        GO
        ADD(m->at, p->speed)
        t->angle[1] -= 32;
        break;
    case 6:
        t->left = 30;
        SPEED(0, 0, 341)
        t->angle[1] = 0;
        t->phase++;
    case 7:
        WAIT
        GO
        ADD(m->at, p->speed)
        break;
    case 8:
        t->left = 32;
        SPEED(0, 0, 480)
        PULL(-15, 0, -15)
        t->angle[1] = 0;
        t->phase++;
    case 9:
        WAIT
        FASTER
        GO
        ADD(m->at, p->speed)
        t->angle[1] -= 32;
        break;
    case 10:
        t->left = 32;
        SPEED(-480, 0, 0)
        PULL(15, 0, -15)
        t->angle[1] = -1024;
        t->phase++;
    case 11:
        if (--t->left <= 0) t->phase = 0;
        FASTER
        GO
        ADD(m->at, p->speed)
        t->angle[1] -= 32;
        break;
    }
}

/* round the dragon, and off */
void go_060ACE2E(Flying *t)
{
    Course *m = &t->course;

    switch (t->phase) {
    case 0:
        t->left = 16;
        SPEED(0, 0, ram_0607FB7C[2] - 480)
        PULL(-40, 0, 30)
        t->angle[1] = -2048;
        t->phase++;
    case 1:
        WAIT
        FASTER
        GO
        t->angle[1] += 64;
        break;
    case 2:
        t->left = 16;
        SPEED(-640, 0, ram_0607FB7C[2])
        PULL(40, 0, 30)
        t->angle[1] = -1024;
        t->phase++;
    case 3:
        WAIT
        FASTER
        GO
        t->angle[1] += 64;
        break;
    case 4:
        t->left = 16;
        SPEED(0, 0, ram_0607FB7C[2] + 480)
        PULL(40, 0, -30)
        t->angle[1] = 0;
        t->phase++;
    case 5:
        WAIT
        FASTER
        GO
        t->angle[1] += 64;
        break;
    case 6:
        t->left = 16;
        SPEED(640, 0, ram_0607FB7C[2])
        PULL(-40, 0, -30)
        t->angle[1] = 1024;
        t->phase++;
    case 7:
        WAIT
        FASTER
        GO
        t->angle[1] += 64;
        break;
    case 8:
        t->phase++;
    case 9:
        GO
        break;
    }
}

/* to the ring round the large one: in twenty steps */
void go_060AD068(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    ALONE
    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED((p->place[0] - m->at[0] - 7680) / 20, 0, (p->place[2] - m->at[2] + 5120) / 20)
        t->phase++;
    case 1:
        THEN(go_060ACA70)
        GO
        ADD(m->at, p->speed)
        break;
    }
}

/* to the ring round the dragon */
void go_060AD146(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    ALONE
    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED((ram_0607CF48.at[0] - m->at[0] + 5120) / 20, 0, (ram_0607CF48.at[2] - m->at[2] - 8960) / 20)
        t->phase++;
    case 1:
        THEN(go_060ACE2E)
        GO
        m->at[0] += ram_0607FB7C[0];
        m->at[2] += ram_0607FB7C[2];
        break;
    }
}

void go_060AD212(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    ALONE
    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED((p->place[0] - m->at[0]) / 20, 0, (p->place[2] - m->at[2] - 12800) / 20)
        t->phase++;
    case 1:
        if (--t->left <= 0) {
            t->phase = 4;
            t->go = go_060ACA70;
        }
        GO
        ADD(m->at, p->speed)
        break;
    }
}

void go_060AD2E6(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED(p->speed[0] - 38, p->speed[1] - 192, p->speed[2])
        t->angle[1] = p->angle[1];
        t->phase++;
    case 1:
        WAIT
        GO
        t->angle[1] += 17;
        break;
    case 2:
        t->left = 40;
        SPEED(-640, 0, 512)
        PULL(44, 12, 6)
        t->phase++;
    case 3:
        WAIT
        FASTER
        GO
        t->angle[1] += 31;
        break;
    case 4:
        t->phase++;
    case 5:
        GO
        break;
    }
}

void go_060AD410(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED(p->speed[0] - 38, p->speed[1] - 192, p->speed[2])
        t->angle[1] = p->angle[1];
        t->phase++;
    case 1:
        WAIT
        GO
        t->angle[1] += 76;
        break;
    case 2:
        t->left = 40;
        SPEED(640, 0, 512)
        PULL(-44, 12, 6)
        t->phase++;
    case 3:
        WAIT
        FASTER
        GO
        t->angle[1] -= 31;
        break;
    case 4:
        t->phase++;
    case 5:
        GO
        break;
    }
}

/* out of it, and straight at the dragon */
void go_060AD536(Flying *t)
{
    Course *m = &t->course;
    Large *p = t->parent;

    switch (t->phase) {
    case 0:
        t->left = 20;
        SPEED(p->speed[0] - 38, p->speed[1] - 192, p->speed[2])
        t->angle[1] = p->angle[1];
        t->phase++;
    case 1:
        WAIT
        GO
        t->angle[1] += 76;
        break;
    case 2:
        t->phase++;
    case 3:
        aim_0601BF1C(m->at, 768, m->speed);
        GO
        break;
    }
}
