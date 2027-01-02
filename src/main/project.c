/* Matrices: four rows of three, the last one the place; and the stack of them. All in 16.16 fixed point. */
typedef long Matrix[12];
extern Matrix *top_matrix;
typedef struct { long at[3]; short x, y, flags, unknown_12; } Seen;     /* 1, 2: outside, far outside; 4: too far; 8: near */

int see_point(long *v, short *to)
{
    long near = 128, far = 0x7d000;
    short y;

    if (v[2] > far || v[2] < near) return 0;
    to[0] = v[0] * 175 / v[2];
    y = v[1] * 159 / v[2];
    to[1] = y;
    return 1;
}

int project(long *v, short *to)
{
    short x;

    to[0] = v[0] * 175 / v[2];
    x = v[1] * 159 / v[2];
    to[1] = x;
    return 1;
}

/* 06026858: where a point is on the screen, and what's wrong with it. 0: something is */
int project_06026858(Seen *p)
{
    long near = 128;
    volatile long far = 0x7d000;

    p->flags = 0;
    if (p->at[2] > far) {
        p->flags |= 4;
        return 0;
    }
    if (p->at[2] < near) {
        p->at[2] = near;
        p->flags |= 8;
    }
    p->x = p->at[0] * 175 / p->at[2];
    if (p->x > 176) {
        p->flags |= 1;
        if (p->x > 511) {
            p->x = 511;
            p->flags |= 2;
        }
    }
    if (p->x < -176) {
        p->flags |= 1;
        if (p->x < -512) {
            p->x = -512;
            p->flags |= 2;
        }
    }
    p->y = p->at[1] * 159 / p->at[2];
    if (p->y > 112) {
        p->flags |= 1;
        if (p->y > 511) {
            p->y = 511;
            p->flags |= 2;
        }
    }
    if (p->y < -112) {
        p->flags |= 1;
        if (p->y < -512) {
            p->y = -512;
            p->flags |= 2;
        }
    }
    if (p->flags) return 0;
    return 1;
}

int is_in_view(long width, long depth)
{
    long at[3];
    Matrix *m = top_matrix;

    at[0] = (*m)[9];
    at[1] = (*m)[10];
    at[2] = (*m)[11];
    if (at[2] - depth <= 0x7d000 && at[2] + depth >= 128 && at[0] - width <= at[2] * 176 / 175 && at[0] + width >= -(at[2] * 176) / 175) return 1;
    return 0;
}

int fits_06026A0C(short *q)
{
    short *p;

    if (*(p = q) > -512 && *p < 511 && p[1] > -512 && p[1] < 511 && p[2] > -512 && p[2] < 511 && p[3] > -512 && p[3] < 511 && p[4] > -512 && p[4] < 511 && p[5] > -512 && p[5] < 511 && p[6] > -512 && p[6] < 511 && p[7] > -512 && p[7] < 511) return 1;
    return 0;
}

/* 06026AA8: the four corners are brought to where they can be drawn. 0: one of them isn't on the screen */
int clip_06026AA8(short (*p)[2])
{
    int out = 0;
    int i = 3;

    do {
        if (p[i][0] < -512 || p[i][0] > 511) {
            if (p[i][0] > 176) {
                out |= 1;
                if (p[i][0] > 511) p[i][0] = 511;
            }
            if (p[i][0] < -176) {
                out |= 1;
                if (p[i][0] < -512) p[i][0] = -512;
            }
        }
        if (p[i][1] < -512 || p[i][1] > 511) {
            if (p[i][1] < -112) {
                out |= 1;
                if (p[i][1] < -512) p[i][1] = -512;
            }
            if (p[i][1] > 112) {
                out |= 1;
                if (p[i][1] > 511) p[i][1] = 511;
            }
        }
    } while (--i >= 0);
    if (out == 0) return 1;
    return 0;
}

/* 06026BBC: a line, with what is too near or outside the picture cut off. 0: nothing is left */
typedef struct { long x, y, z; } Place;
long fixed_mul(long a, long b);
long fixed_div(long a, long b);
long fixed_mul_div(long a, long b, long c);

/* one side: the end beyond it is brought to where the line from a to b meets it. SIDE is + or - */
#define CUT(u, v, SIDE, WIDTH) \
    if (SIDE a##u > az) { \
        old = a##u; \
        a##u = fixed_div(fixed_mul(az, b##u - a##u) - fixed_mul(a##u, bz - az), az + ((WIDTH) - bz)); \
        if (b##u - old) a##v = fixed_mul_div(b##v - a##v, a##u - old, b##u - old) + a##v; \
        else a##v = fixed_mul_div(b##v - a##v, SIDE a##u - az, bz - az) + a##v; \
        az = SIDE a##u; \
    } else if (SIDE b##u > bz) { \
        old = b##u; \
        b##u = fixed_div(fixed_mul(az, b##u - a##u) - fixed_mul(a##u, bz - az), az + ((WIDTH) - bz)); \
        if (old - a##u) b##v = fixed_mul_div(b##v - a##v, b##u - a##u, old - a##u) + a##v; \
        else b##v = fixed_mul_div(b##v - a##v, SIDE b##u - az, bz - az) + a##v; \
        bz = SIDE b##u; \
    }

int clip_06026BBC(long line[2][3], long seen[2][3])
{
    long bz, by, bx, az, ay, ax;
    long old;

    if (line[0][2] < 896 && line[1][2] < 896) return 0;
    if (line[0][2] < 896) {
        old = fixed_div(896 - line[0][2], line[1][2] - line[0][2]);
        az = 896;
        ax = fixed_mul(line[1][0] - line[0][0], old) + line[0][0];
        ay = fixed_mul(line[1][1] - line[0][1], old) + line[0][1];
        bx = line[1][0];
        by = line[1][1];
        bz = line[1][2];
    } else if (line[1][2] < 896) {
        ax = line[0][0];
        ay = line[0][1];
        az = line[0][2];
        old = fixed_div(896 - line[0][2], line[1][2] - line[0][2]);
        bz = 896;
        bx = fixed_mul(line[1][0] - line[0][0], old) + line[0][0];
        by = fixed_mul(line[1][1] - line[0][1], old) + line[0][1];
    } else {
        ax = line[0][0];
        ay = line[0][1];
        az = line[0][2];
        bx = line[1][0];
        by = line[1][1];
        bz = line[1][2];
    }
    if (ax > az && bx > bz) return 0;
    CUT(x, y, +, bx - ax)
    if (-ax > az && -bx > bz) return 0;
    CUT(x, y, -, ax - bx)
    if (ay > az && by > bz) return 0;
    CUT(y, x, +, by - ay)
    if (-ay > az && -by > bz) return 0;
    CUT(y, x, -, ay - by)
    seen[0][0] = ax;
    seen[0][1] = ay;
    seen[0][2] = az;
    seen[1][0] = bx;
    seen[1][1] = by;
    seen[1][2] = bz;
    return 1;
}
