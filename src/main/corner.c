/* 0603146C: a flat thing's four corners: where they are on the screen */
typedef long Matrix[12];

extern Matrix *top_matrix;
void transform_0601F2BC(long *v, long *to, Matrix *m);
int see_point(long *v, short *to);
void project(long *v, short *to);
short arctangent(long y, long x);
long fixed_mul(long a, long b);
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;
#define SINES ((SineTable *)0x200000)

/* 0: one of them can't be seen */
int see_corners(long v[4][3], Matrix *m, short to[4][2])
{
    long at[4][3];

    transform_0601F2BC(v[0], *at, m);
    transform_0601F2BC(v[1], at[1], m);
    transform_0601F2BC(v[2], at[2], m);
    transform_0601F2BC(v[3], at[3], m);
    if (see_point(*at, to[0]) && see_point(at[1], to[1]) && see_point(at[2], to[2]) && see_point(at[3], to[3])) return 1;
    return 0;
}

/* the same with the matrix that is in use; and how far the middle is */
int see_corners_deep(long v[4][3], short to[4][2], long *depth)
{
    long at[4][3];
    Matrix *m = top_matrix;

    transform_0601F2BC(v[0], at[0], m);
    transform_0601F2BC(v[1], at[1], m);
    transform_0601F2BC(v[2], at[2], m);
    transform_0601F2BC(v[3], at[3], m);
    if (see_point(at[0], to[0]) && see_point(at[1], to[1]) && see_point(at[2], to[2]) && see_point(at[3], to[3])) {
        *depth = at[0][2] + at[1][2] + at[2][2] + at[3][2] >> 2;
        return 1;
    }
    return 0;
}

/* 060315C0: a line as wide as it is, seen from the camera: its four corners, and how far its middle is. 0: an end can't be seen */
int see_band(long line[2][3], long *width, short to[4][2], long *depth)
{
    long at[2][3];
    long v[3];
    short size[2][2];
    short across[2], down[2];
    Matrix *m = top_matrix;
    short a;
    short *q;
    struct { short x0, y0, x1, y1, x2, y2, x3, y3; } *c;

    transform_0601F2BC(line[0], at[0], m);
    transform_0601F2BC(line[1], at[1], m);
    if (!see_point(at[0], to[0])) return 0;
    if (!see_point(at[1], to[3])) return 0;
    q = to[0];
    c = (void *)q;
    c->x1 = q[0];
    c->y1 = q[1];
    c->x2 = q[6];
    c->y2 = q[7];
    v[0] = width[0];
    v[1] = width[1];
    v[2] = at[0][2];
    project(v, size[0]);
    v[2] = at[1][2];
    project(v, size[1]);
    if (q[7] - q[1] == 0 && q[6] - q[0] == 0) {
        across[0] = 0;
        down[0] = size[0][0] / 2;
        across[1] = 0;
        down[1] = size[1][0] / 2;
    } else {
        a = arctangent(c->y3 - c->y0, c->x3 - c->x0);
        across[0] = fixed_mul(size[0][0] / 2, SINES->sine[a & 4095]);
        down[0] = fixed_mul(size[0][0] / 2, SINES->cosine[a & 4095]);
        across[1] = fixed_mul(size[1][0] / 2, SINES->sine[a & 4095]);
        down[1] = fixed_mul(size[1][0] / 2, SINES->cosine[a & 4095]);
    }
    c->x0 += across[0] - down[0];
    c->y0 += -down[0] - across[0];
    c->x1 += -across[0] - down[0];
    c->y1 += down[0] - across[0];
    c->x2 += down[1] - across[1];
    c->y2 += down[1] + across[1];
    c->x3 += across[1] + down[1];
    c->y3 += across[1] - down[1];
    *depth = at[0][2] + at[1][2] >> 1;
    return 1;
}
