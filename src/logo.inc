/* The first two logos are one routine: LOGO its name, LETTERS and MOTION what comes in */
void LOGO(Logo *t)
{
    switch (t->step) {
    case 0:
        BEGIN(157)
    case 1:
        if (t->left-- != 0) {
            init_matrices(ram_0607CFB4);
            place_eye((void *)0x2ded40, t->now);
            TURN_VIEW
            MOVE_VIEW
            DRAW(LETTERS, MOTION, t->now++)
            DRAW(ram_060A85A4, 0, 0)
            TAKEN(132)
            break;
        }
        t->now = 0;
        t->left = 103;
        t->step++;
    case 2:
        if (t->left-- != 0) {
            init_matrices(ram_0607CFB4);
            place_eye((void *)0x2ded40, t->now + 157);
            TURN_VIEW
            MOVE_VIEW
            DRAW(ram_060A80A4, 0x2cff94, t->now++)
            DRAW(ram_060A85A4, 0, 0)
        } else {
            SHOWN
        }
        break;
    case 3:
        if (t->left-- <= 0) ram_06084BD8 = 1;
        break;
    case 4:
        LOOK_AROUND
        DRAW(LETTERS, MOTION, t->now)
        DRAW(ram_060A85A4, 0, 0)
        break;
    }
}
