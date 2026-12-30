/* 0601F1A8: a point through a matrix: all of it, or one coordinate; and 060267C0: where it is on the screen. */
typedef struct { long at[3]; short x, y, flags, unknown_12; } Seen;     /* 1, 2: outside, far outside; 4: too far; 8: near */
typedef long Matrix[12];

extern Matrix *top_matrix;
long fixed_mul(long a, long b);

void transform_0601F224(long *v, long *to, Matrix *m)
{
    to[0] = fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
    to[1] = fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
    to[2] = fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
}

void transform_0601F2BC(long *v, long *to, Matrix *m)
{
    to[0] = fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
    to[1] = fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
    to[2] = fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
}

long transform_x(long *v, Matrix *m)
{
    return fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
}

long transform_y(long *v, Matrix *m)
{
    return fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
}

long transform_z(long *v, Matrix *m)
{
    return fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
}

int transform_near(long *v, long *to, Matrix *m)
{
    to[2] = fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
    if ((to[2] < 128) | (to[2] > 0x7d000)) return 0;
    to[0] = fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
    to[1] = fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
    return 1;
}

void transform_short(short *v, long *to, Matrix *m)
{
    to[0] = fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
    to[1] = fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
    to[2] = fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
}

long transform_short_x(short *v, Matrix *m)
{
    return fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]) + (*m)[9];
}

long transform_short_y(short *v, Matrix *m)
{
    return fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]) + (*m)[10];
}

long transform_short_z(short *v, Matrix *m)
{
    return fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]) + (*m)[11];
}

void rotate_short(short *v, short *to, Matrix *m)
{
    to[0] = fixed_mul((*m)[0], v[0]) + fixed_mul((*m)[3], v[1]) + fixed_mul((*m)[6], v[2]);
    to[1] = fixed_mul((*m)[1], v[0]) + fixed_mul((*m)[4], v[1]) + fixed_mul((*m)[7], v[2]);
    to[2] = fixed_mul((*m)[2], v[0]) + fixed_mul((*m)[5], v[1]) + fixed_mul((*m)[8], v[2]);
}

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
    volatile long far = 0x7d000;

    p->flags = 0;
    if (p->at[2] > far) {
        p->flags |= 4;
        return 0;
    }
    if (p->at[2] < 128) {
        p->at[2] = 128;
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
