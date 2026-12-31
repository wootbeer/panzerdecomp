/* 0600433C: angles from lengths, by tables that are loaded to 205000h. A turn is 1000h, 1.0 is 10000h. */
#define ARCTANGENTS ((short *)0x205000)
/* arcsines, in smaller steps the nearer it is to 1 */
#define ARCSINES_1 ((short *)0x206002)
#define ARCSINES_2 ((short *)0x206702)
#define ARCSINES_3 ((short *)0x206802)
#define ARCSINES_4 ((short *)0x206902)
#define ARCSINES_5 ((short *)0x206a02)

int fold_octant(long *a, long *b);
short unfold_octant(int octant, short angle);
long square_root(long x);
long fixed_mul(long a, long b);

short arctangent(long a, long b)
{
    int octant = fold_octant(&a, &b);
    short angle = ARCTANGENTS[(a << 11) / b];

    return unfold_octant(octant, angle);
}

/* makes both positive, and a the smaller one */
int fold_octant(long *a, long *b)
{
    int octant;
    long t;

    if (*a >= 0) {
        if (*b >= 0) octant = 0;
        else {
            *b = -*b;
            octant = 2;
        }
    } else {
        *a = -*a;
        if (*b >= 0) octant = 6;
        else {
            *b = -*b;
            octant = 4;
        }
    }
    if (*a > *b) {
        t = *b;
        *b = *a;
        *a = t;
        octant++;
    }
    return octant;
}

short unfold_octant(int octant, short angle)
{
    switch (octant) {
    case 1:
        angle = 0x400 - angle;
        break;
    case 3:
        angle = angle + 0x400;
        break;
    case 2:
        angle = 0x800 - angle;
        break;
    case 4:
        angle = angle + 0x800;
        break;
    case 5:
        angle = 0xc00 - angle;
        break;
    case 7:
        angle = angle + 0xc00;
        break;
    case 6:
        angle = 0x1000 - angle;
        break;
    }
    return angle;
}

short arcsine(long x)
{
    long zero = 0;
    int negative = zero;
    short angle;

    if (x < zero) {
        x = -x;
        negative = -1;
    }
    if (x < 0xe000) angle = ARCSINES_1[x >> 6];
    else if (x < 0xf000) angle = ARCSINES_2[x - 0xe000 >> 5];
    else if (x < 0xf800) angle = ARCSINES_3[x - 0xf000 >> 4];
    else if (x < 0xfc00) angle = ARCSINES_4[x - 0xf800 >> 3];
    else angle = ARCSINES_5[x - 0xfc00];
    if (negative) angle = -angle;
    return angle;
}

short arccosine(long x)
{
    long zero = 0;
    int negative = zero;
    short angle;

    if (x < zero) {
        x = -x;
        negative = -1;
    }
    if (x < 0xe000) angle = ARCSINES_1[x >> 6];
    else if (x < 0xf000) angle = ARCSINES_2[x - 0xe000 >> 5];
    else if (x < 0xf800) angle = ARCSINES_3[x - 0xf000 >> 4];
    else if (x < 0xfc00) angle = ARCSINES_4[x - 0xf800 >> 3];
    else angle = ARCSINES_5[x - 0xfc00];
    if (negative == 0) angle = 0x400 - angle;
    else angle = angle + 0x400;
    return angle;
}

long square_root(long x)
{
    long rest, twice, root;
    int i;

    twice = root = rest = 0;
    i = 30;
    do {
        rest <<= 2;
        rest += x >> i & 3;
        root <<= 1;
        twice <<= 1;
        twice++;
        rest -= twice;
        if (rest >= 0) {
            root++;
            twice++;
        } else {
            rest += twice;
            twice--;
        }
        i -= 2;
    } while (i >= 0);
    i = 7;
    do {
        rest <<= 2;
        root <<= 1;
        twice <<= 1;
        twice++;
        rest -= twice;
        if (rest >= 0) {
            root++;
            twice++;
        } else {
            rest += twice;
            twice--;
        }
        i--;
    } while (i >= 0);
    return root;
}

/* how far up and around a direction is */
int angles_of(long *v, short *angles)
{
    long flat;

    if (v[0] == 0 && v[2] == 0) {
        if (v[1] >= 0) angles[0] = 0x400;
        else angles[0] = -0x400;
        return 1;
    }
    flat = square_root(fixed_mul(v[0], v[0]) + fixed_mul(v[2], v[2]));
    if (v[1] >= 0) angles[0] = arctangent(v[1], flat);
    else angles[0] = -arctangent(-v[1], flat);
    angles[1] = arctangent(v[0], v[2]);
    return 1;
}

/* the same, for one who looks the other way */
int angles_from(long *v, short *angles)
{
    long flat;

    if (v[0] == 0 && v[2] == 0) {
        if (v[1] >= 0) {
            angles[0] = 0x400;
            angles[1] = 0x800;
        } else {
            angles[0] = -0x400;
            angles[1] = 0;
        }
        return 1;
    }
    flat = square_root(fixed_mul(v[0], v[0]) + fixed_mul(v[2], v[2]));
    if (v[1] >= 0) angles[0] = arctangent(v[1], flat);
    else angles[0] = -arctangent(-v[1], flat);
    angles[1] = arctangent(-v[0], -v[2]);
    return 1;
}
