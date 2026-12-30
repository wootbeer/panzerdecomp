/* Matrices: four rows of three, the last one the place; and the stack of them. All in 16.16 fixed point. */
typedef long Matrix[12];
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
extern Matrix identity, ram_06046154;
extern Matrix *top_matrix;
long fixed_mul(long a, long b);
void copy_matrix(Matrix *from, Matrix *to);
void mul_matrix(Matrix *a, Matrix *b, Matrix *to);
Matrix *set_matrix(Matrix *m);
void translate(long *v, Matrix *m);
void translate_x(long x, Matrix *m);
void translate_y(long y, Matrix *m);
void translate_z(long z, Matrix *m);
void translate_by(long x, long y, long z, Matrix *m);
void translate_short(short *v, Matrix *m);
void rotate_x(short a, Matrix *m);
void rotate_y(short a, Matrix *m);
void rotate_z(short a, Matrix *m);
/* 060202BC: the three angles of a matrix */
long fixed_div(long a, long b);
long square_root(long x);
long dot3(long *a, long *b);
short arccosine(long x);
short arctangent(long y, long x);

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

void init_matrices(Matrix *stack)
{
    top_matrix = stack;
    copy_matrix(&identity, *(Matrix *volatile *)&top_matrix);
}

Matrix *push_matrix(void)
{
    Matrix *m = top_matrix;

    top_matrix++;
    copy_matrix(m, top_matrix);
    return top_matrix;
}

Matrix *pop_matrix(void)
{
    top_matrix--;
    return top_matrix;
}

Matrix *set_matrix(Matrix *m)
{
    copy_matrix(m, top_matrix);
    return top_matrix;
}

Matrix *mul_top(Matrix *m)
{
    Matrix old;

    copy_matrix(top_matrix, &old);
    mul_matrix(m, &old, top_matrix);
    return top_matrix;
}

void translate_top(long *v)
{
    translate(v, top_matrix);
}

void translate_top_x(long x)
{
    translate_x(x, top_matrix);
}

void translate_top_y(long y)
{
    translate_y(y, top_matrix);
}

void translate_top_z(long z)
{
    translate_z(z, top_matrix);
}

void translate_top_by(long x, long y, long z)
{
    translate_by(x, y, z, top_matrix);
}

void translate_top_short(short *v)
{
    translate_short(v, top_matrix);
}

void rotate_top_x(short a)
{
    rotate_x(a, top_matrix);
}

void rotate_top_y(short a)
{
    rotate_y(a, top_matrix);
}

void rotate_top_z(short a)
{
    rotate_z(a, top_matrix);
}

void rotate_top_zxy(short *a)
{
    rotate_top_z(a[2]);
    rotate_top_x(a[0]);
    rotate_top_y(a[1]);
}

void rotate_top_xyz(short *a)
{
    rotate_top_x(a[0]);
    rotate_top_y(a[1]);
    rotate_top_z(a[2]);
}

void rotate_top_zyx(short *a)
{
    rotate_top_z(a[2]);
    rotate_top_y(a[1]);
    rotate_top_x(a[0]);
}

void rotate_top(short a, int axis)
{
    switch (axis) {
    case 0:
        rotate_top_x(a);
        break;
    case 1:
        rotate_top_y(a);
        break;
    case 2:
        rotate_top_z(a);
        break;
    }
}

void scale_top_x(long s)
{
    Matrix *m = top_matrix;

    (*m)[0] = fixed_mul((*m)[0], s);
    (*m)[1] = fixed_mul((*m)[1], s);
    (*m)[2] = fixed_mul((*m)[2], s);
}

void scale_top_y(long s)
{
    Matrix *m = top_matrix;

    (*m)[3] = fixed_mul((*m)[3], s);
    (*m)[4] = fixed_mul((*m)[4], s);
    (*m)[5] = fixed_mul((*m)[5], s);
}

void scale_top_z(long s)
{
    Matrix *m = top_matrix;

    (*m)[6] = fixed_mul((*m)[6], s);
    (*m)[7] = fixed_mul((*m)[7], s);
    (*m)[8] = fixed_mul((*m)[8], s);
}

void scale_top(long *v)
{
    Matrix *m = top_matrix;

    (*m)[0] = fixed_mul((*m)[0], v[0]);
    (*m)[1] = fixed_mul((*m)[1], v[0]);
    (*m)[2] = fixed_mul((*m)[2], v[0]);
    (*m)[3] = fixed_mul((*m)[3], v[1]);
    (*m)[4] = fixed_mul((*m)[4], v[1]);
    (*m)[5] = fixed_mul((*m)[5], v[1]);
    (*m)[6] = fixed_mul((*m)[6], v[2]);
    (*m)[7] = fixed_mul((*m)[7], v[2]);
    (*m)[8] = fixed_mul((*m)[8], v[2]);
}

Matrix *push_this_matrix(Matrix *m)
{
    Matrix *to;

    top_matrix++;
    to = top_matrix;
    copy_matrix(m, to);
    return top_matrix;
}

void translate(long *v, Matrix *m)
{
    (*m)[9] += fixed_mul(v[0], (*m)[0]) + fixed_mul(v[1], (*m)[3]) + fixed_mul(v[2], (*m)[6]);
    (*m)[10] += fixed_mul(v[0], (*m)[1]) + fixed_mul(v[1], (*m)[4]) + fixed_mul(v[2], (*m)[7]);
    (*m)[11] += fixed_mul(v[0], (*m)[2]) + fixed_mul(v[1], (*m)[5]) + fixed_mul(v[2], (*m)[8]);
}

void translate_x(long x, Matrix *m)
{
    (*m)[9] += fixed_mul(x, (*m)[0]);
    (*m)[10] += fixed_mul(x, (*m)[1]);
    (*m)[11] += fixed_mul(x, (*m)[2]);
}

void translate_y(long y, Matrix *m)
{
    (*m)[9] += fixed_mul(y, (*m)[3]);
    (*m)[10] += fixed_mul(y, (*m)[4]);
    (*m)[11] += fixed_mul(y, (*m)[5]);
}

void translate_z(long z, Matrix *m)
{
    (*m)[9] += fixed_mul(z, (*m)[6]);
    (*m)[10] += fixed_mul(z, (*m)[7]);
    (*m)[11] += fixed_mul(z, (*m)[8]);
}

void translate_by(long x, long y, long z, Matrix *m)
{
    (*m)[9] += fixed_mul(x, (*m)[0]) + fixed_mul(y, (*m)[3]) + fixed_mul(z, (*m)[6]);
    (*m)[10] += fixed_mul(x, (*m)[1]) + fixed_mul(y, (*m)[4]) + fixed_mul(z, (*m)[7]);
    (*m)[11] += fixed_mul(x, (*m)[2]) + fixed_mul(y, (*m)[5]) + fixed_mul(z, (*m)[8]);
}

void translate_short(short *v, Matrix *m)
{
    (*m)[9] += fixed_mul(v[0], (*m)[0]) + fixed_mul(v[1], (*m)[3]) + fixed_mul(v[2], (*m)[6]);
    (*m)[10] += fixed_mul(v[0], (*m)[1]) + fixed_mul(v[1], (*m)[4]) + fixed_mul(v[2], (*m)[7]);
    (*m)[11] += fixed_mul(v[0], (*m)[2]) + fixed_mul(v[1], (*m)[5]) + fixed_mul(v[2], (*m)[8]);
}

void rotate_x(short a, Matrix *m)
{
    Matrix r, old;
    long *p;
    SineTable *table = (SineTable *)0x200000;
    long s = table->sine[a & 0xfff];
    long c = table->cosine[a & 0xfff];

    p = r;
    p[0] = 0x10000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = c;
    p[5] = s;
    p[6] = 0;
    p[7] = -s;
    p[8] = c;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    copy_matrix(m, &old);
    mul_matrix(&r, &old, m);
}

void rotate_y(short a, Matrix *m)
{
    Matrix r, old;
    long *p;
    SineTable *table = (SineTable *)0x200000;
    long s = table->sine[a & 0xfff];
    long c = table->cosine[a & 0xfff];

    p = r;
    p[0] = c;
    p[1] = 0;
    p[2] = -s;
    p[3] = 0;
    p[4] = 0x10000;
    p[5] = 0;
    p[6] = s;
    p[7] = 0;
    p[8] = c;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    copy_matrix(m, &old);
    mul_matrix(&r, &old, m);
}

void rotate_z(short a, Matrix *m)
{
    Matrix r, old;
    long *p;
    SineTable *table = (SineTable *)0x200000;
    long s = table->sine[a & 0xfff];
    long c = table->cosine[a & 0xfff];

    p = r;
    p[0] = c;
    p[1] = s;
    p[2] = 0;
    p[3] = -s;
    p[4] = c;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0x10000;
    p[9] = 0;
    p[10] = 0;
    p[11] = 0;
    copy_matrix(m, &old);
    mul_matrix(&r, &old, m);
}

void scale_x(long s, Matrix *m)
{
    (*m)[0] = fixed_mul((*m)[0], s);
    (*m)[1] = fixed_mul((*m)[1], s);
    (*m)[2] = fixed_mul((*m)[2], s);
}

void scale_y(long s, Matrix *m)
{
    (*m)[3] = fixed_mul((*m)[3], s);
    (*m)[4] = fixed_mul((*m)[4], s);
    (*m)[5] = fixed_mul((*m)[5], s);
}

void scale_z(long s, Matrix *m)
{
    (*m)[6] = fixed_mul((*m)[6], s);
    (*m)[7] = fixed_mul((*m)[7], s);
    (*m)[8] = fixed_mul((*m)[8], s);
}

void scale(long *v, Matrix *m)
{
    (*m)[0] = fixed_mul((*m)[0], v[0]);
    (*m)[1] = fixed_mul((*m)[1], v[0]);
    (*m)[2] = fixed_mul((*m)[2], v[0]);
    (*m)[3] = fixed_mul((*m)[3], v[1]);
    (*m)[4] = fixed_mul((*m)[4], v[1]);
    (*m)[5] = fixed_mul((*m)[5], v[1]);
    (*m)[6] = fixed_mul((*m)[6], v[2]);
    (*m)[7] = fixed_mul((*m)[7], v[2]);
    (*m)[8] = fixed_mul((*m)[8], v[2]);
}

/* 0601FFF0: one, then the other; what mul_matrix does, before it was written by hand */
void mul_matrix_0601FFF0(Matrix *first, Matrix *second, Matrix *to)
{

    (*to)[0] = fixed_mul((*first)[0], (*second)[0]) + fixed_mul((*first)[1], (*second)[3]) + fixed_mul((*first)[2], (*second)[6]);
    (*to)[1] = fixed_mul((*first)[0], (*second)[1]) + fixed_mul((*first)[1], (*second)[4]) + fixed_mul((*first)[2], (*second)[7]);
    (*to)[2] = fixed_mul((*first)[0], (*second)[2]) + fixed_mul((*first)[1], (*second)[5]) + fixed_mul((*first)[2], (*second)[8]);
    (*to)[3] = fixed_mul((*first)[3], (*second)[0]) + fixed_mul((*first)[4], (*second)[3]) + fixed_mul((*first)[5], (*second)[6]);
    (*to)[4] = fixed_mul((*first)[3], (*second)[1]) + fixed_mul((*first)[4], (*second)[4]) + fixed_mul((*first)[5], (*second)[7]);
    (*to)[5] = fixed_mul((*first)[3], (*second)[2]) + fixed_mul((*first)[4], (*second)[5]) + fixed_mul((*first)[5], (*second)[8]);
    (*to)[6] = fixed_mul((*first)[6], (*second)[0]) + fixed_mul((*first)[7], (*second)[3]) + fixed_mul((*first)[8], (*second)[6]);
    (*to)[7] = fixed_mul((*first)[6], (*second)[1]) + fixed_mul((*first)[7], (*second)[4]) + fixed_mul((*first)[8], (*second)[7]);
    (*to)[8] = fixed_mul((*first)[6], (*second)[2]) + fixed_mul((*first)[7], (*second)[5]) + fixed_mul((*first)[8], (*second)[8]);
    (*to)[9] = fixed_mul((*first)[9], (*second)[0]) + fixed_mul((*first)[10], (*second)[3]) + fixed_mul((*first)[11], (*second)[6]) + (*second)[9];
    (*to)[10] = fixed_mul((*first)[9], (*second)[1]) + fixed_mul((*first)[10], (*second)[4]) + fixed_mul((*first)[11], (*second)[7]) + (*second)[10];
    (*to)[11] = fixed_mul((*first)[9], (*second)[2]) + fixed_mul((*first)[10], (*second)[5]) + fixed_mul((*first)[11], (*second)[8]) + (*second)[11];
}

/* 0601F224: the same as transform, once more */
/* 060267C0: where a point is on the screen, if it is in front of the camera */
/* is the top matrix's place in view, with something of this size round it? */
/* 06020274: a place turned by two angles, over and across */
void turn_06020274(long *v, short *angles, long *to)
{
    Matrix m;

    copy_matrix(ram_06046154, m);
    rotate_x(angles[0], m);
    rotate_y(*(short *)((char *)angles + 2), m);
    transform_0601F224(v, to, m);
}

void find_turn(short *to, Matrix *m)
{
    long v[3], w[3];
    long a, b, c;
    long x, y, z;

    v[0] = (*m)[8];
    v[1] = 0;
    v[2] = -(*m)[6];
    w[0] = (*m)[0];
    w[1] = (*m)[1];
    w[2] = (*m)[2];
    a = fixed_mul(v[0], v[0]) + fixed_mul(v[1], v[1]) + fixed_mul(v[2], v[2]);
    b = fixed_mul(w[0], w[0]) + fixed_mul(w[1], w[1]) + fixed_mul(w[2], w[2]);
    c = fixed_div(dot3(v, w), square_root(fixed_mul(a, b)));
    if (c < -0x10000) c = -0x10000;
    if (c > 0x10000) c = 0x10000;
    z = arccosine(c);
    if ((*m)[1] > 0) z = -z;
    a = fixed_mul((*m)[6], (*m)[6]) + fixed_mul((*m)[8], (*m)[8]);
    b = (*m)[7];
    x = arctangent(b, a);
    rotate_z(z, m);
    rotate_x(x, m);
    v[0] = (*m)[0];
    v[1] = 0;
    v[2] = (*m)[2];
    a = fixed_mul(v[0], v[0]) + fixed_mul(v[2], v[2]);
    c = fixed_div((*m)[0], square_root(a));
    if (c < -0x10000) c = -0x10000;
    if (c > 0x10000) c = 0x10000;
    y = arccosine(c);
    if ((*m)[2] < 0) y = -y;
    to[0] = -x & 4095;
    to[1] = -y & 4095;
    to[2] = -z & 4095;
}

/* 060204A0: the opposite of a matrix; but the result stays here, and nothing calls this */
void invert_060204A0(Matrix *m)
{
    Matrix to;
    long by;

    by = (*m)[6] * (*m)[5] * (*m)[1] - (*m)[7] * (*m)[5] * (*m)[0] - (*m)[3] * (*m)[8] * (*m)[1] - (*m)[6] * (*m)[4] * (*m)[2]
        + (*m)[4] * (*m)[8] * (*m)[0] + (*m)[2] * (*m)[3] * (*m)[7];
    to[0] = ((*m)[4] * (*m)[8] - (*m)[7] * (*m)[5]) / by;
    to[3] = ((*m)[7] * (*m)[2] - (*m)[8] * (*m)[1]) / by;
    to[6] = ((*m)[5] * (*m)[1] - (*m)[4] * (*m)[2]) / by;
    to[9] = 0;
    to[1] = ((*m)[6] * (*m)[5] - (*m)[3] * (*m)[8]) / by;
    to[4] = ((*m)[8] * (*m)[0] - (*m)[6] * (*m)[2]) / by;
    to[7] = ((*m)[3] * (*m)[2] - (*m)[5] * (*m)[0]) / by;
    to[10] = 0;
    to[2] = ((*m)[3] * (*m)[7] - (*m)[6] * (*m)[4]) / by;
    to[5] = ((*m)[6] * (*m)[1] - (*m)[7] * (*m)[0]) / by;
    to[8] = ((*m)[4] * (*m)[0] - (*m)[3] * (*m)[1]) / by;
    to[11] = 0;
}
