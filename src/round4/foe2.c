/* 0609FC08: one that is shown simpler the further away it is; it is hit where its picture is, in a triangle */
#include "foe.h"
extern short ram_060C22E0[][3][3];
void share_06023638(void *shape, int colour);
void turn_point_near(short *from, long *to, long *m);
void touch_0609FDAC(Flyer *t);

/* a corner of the triangle that is its own */
typedef struct { short of[3][3]; } Corners;          /* 18 bytes each */
#define CORNER(i) ((Corners *)&((char *)ram_060C22E0)[(char)((char)n * 18)])->of[i]

int is_nearer_0609FC08(Flyer *t, long d, int axis)
{
    if (abs(t->at[axis] - (&ram_0607FB70[0])[axis]) < d) return 1;
    return 0;
}

int is_further_0609FC60(Flyer *t, long d, int axis)
{
    if (abs(t->at[axis] - (&ram_0607FB70[0])[axis]) > d) return 1;
    return 0;
}

void draw_0609FCAC(Flyer *t)
{
    long far[4] = { 0x9600, 0xfa00, 0x14500, 0x7fffffff };      /* 060C22D0 */
    short a[3];
    Matrix *m;
    int i;

    a[0] = t->angle[0] + t->swing[0];
    a[1] = t->angle[1] + t->swing[1];
    a[2] = t->angle[2] + t->swing[2];
    push_matrix();
    translate_top(t->at);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
    rotate_top_z(a[2]);
    m = top_matrix;
    t->drawn_at[0] = (*m)[9];
    t->drawn_at[1] = (*m)[10];
    t->drawn_at[2] = (*m)[11];
    for (i = 0; t->drawn_at[2] > far[i]; i++) ;
    share_06023638(t->shape, i << 8);
    touch_0609FDAC(t);
    pop_matrix();
}

void touch_0609FDAC(Flyer *t)
{
    long unused[3], v[3][3];
    long *m = (long *)top_matrix;
    int n = t->time;

    turn_point_near(CORNER(0), v[0], m);
    turn_point_near(CORNER(1), v[1], m);
    turn_point_near(CORNER(2), v[2], m);
    add_to_layer(&t->body, v[0]);
    HARMS(&t->body, 0, 32, (long *)0)
    t->body.is_hit = 0;
    t->body.tests = 1;
    set_triangle(&t->body, v[0], v[1], v[2]);
}

void hit_0609FE4E(Flyer *t)
{
    if (t->body.is_hit != 0) {
        switch (t->body.hit.group) {
        case 1:
            switch (t->body.hit.c) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                t->life[0] -= 1;
                break;
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
                t->life[0] -= 5;
                break;
            }
            if (t->life[0] <= 0) {
                PLAY(25, 127)
                GO_ON(t, t->done = 3)
            } else PLAY(24, 127)
            break;
        case 0:
            PLAY(25, 127)
            GO_ON(t, t->done = 3)
            break;
        }
    }
}
