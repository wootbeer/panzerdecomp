/* 0609004C: the three Sega logos */
#include "logos.h"

#define LOGO step_0609004C
#define LETTERS ram_06098A04
#define MOTION 0x2a3e70
#include "logo.inc"
#undef LOGO
#undef LETTERS
#undef MOTION

#define LOGO step_06090630
#define LETTERS ram_0609FF8C
#define MOTION 0x2cb8fc
#include "logo.inc"

void step_06090C14(Logo *t)
{
    switch (t->step) {
    case 0:
        BEGIN(70)
    case 1:
        if (t->left-- != 0) {
            init_matrices(ram_0607CFB4);
            place_eye((void *)0x2df79c, t->now + 1);
            TURN_VIEW
            MOVE_VIEW
            DRAW(ram_060AFD64, 0x2dbb74, t->now++)
            TAKEN(50)
            break;
        }
        t->now = 0;
        t->left = 30;
        t->step++;
    case 2:
        if (t->left-- != 0) {
            init_matrices(ram_0607CFB4);
            place_eye((void *)0x2df79c, t->now + 71);
            TURN_VIEW
            MOVE_VIEW
            DRAW(ram_060B03EC, 0x2dd200, t->now++)
        } else {
            SHOWN
        }
        break;
    case 3:
        if (t->left-- <= 0) ram_06084BD8 = 1;
        break;
    case 4:
        LOOK_AROUND
        DRAW(ram_060AFD64, 0x2dbb74, t->now)
        break;
    }
}

