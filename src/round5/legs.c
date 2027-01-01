/* 060AB1AE: two ways to go, in straight legs */
typedef struct { long at[3], speed[3]; } Flight;
typedef struct { char unknown_00[24]; long leg, left; long unknown_20[6]; Flight flight; long unknown_50[8]; short turns[3]; } Goer;
#define GOES { f->at[0] += f->speed[0]; f->at[1] += f->speed[1]; f->at[2] += f->speed[2]; }
#define NEXT(time, x, y, z) \
        if (--t->left <= 0) { \
        t->leg++; \
        t->left = time; \
        f->speed[0] = x; \
        f->speed[1] = y; \
        f->speed[2] = z; } \
        break;

void go_060AB1AE(Goer *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 109;
        f->speed[0] = 279;
        f->speed[1] = -1049;
        f->speed[2] = 0;
        t->leg++;
    case 1:
        GOES
        t->turns[1] += 4;
        NEXT(36, 139, 0, -769)
    case 2:
        GOES
        t->turns[1] += 3;
        NEXT(36, -139, 0, -769)
    case 3:
        GOES
        t->turns[1] -= 3;
        NEXT(36, -139, 0, -629)
    case 4:
        GOES
        t->turns[1] -= 3;
        NEXT(36, 139, 0, -629)
    case 5:
        GOES
        t->turns[1] += 3;
        NEXT(36, 139, 0, -769)
    case 6:
        GOES
        t->turns[1] += 3;
        NEXT(36, -139, 139, -769)
    case 7:
        GOES
        t->turns[1] -= 3;
        NEXT(36, 0, 0, -1539)
    case 8:
        GOES
        break;
    }
}

void go_060AB414(Goer *t)
{
    Flight *f = &t->flight;

    switch (t->leg) {
    case 0:
        t->left = 109;
        f->speed[0] = -373;
        f->speed[1] = -1259;
        f->speed[2] = 186;
        t->leg++;
    case 1:
        GOES
        t->turns[1] -= 4;
        NEXT(109, 116, 0, -349)
    case 2:
        GOES
        NEXT(36, 69, 0, -909)
    case 3:
        GOES
        NEXT(36, -69, 0, -909)
    case 4:
        GOES
        NEXT(36, -69, 0, -1189)
    case 5:
        GOES
        NEXT(182, 0, 0, -1539)
    case 6:
        GOES
        break;
    }
}
