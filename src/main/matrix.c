/* Matrices: four rows of three, the last one the place; and the stack of them. All in 16.16 fixed point. */
typedef long Matrix[12];

#define SINES ((long *)0x200000)        /* a turn is 1000h; a quarter more of it, for the cosines */

extern Matrix identity;
extern Matrix *top_matrix;

long fixed_mul(long a, long b);
void copy_matrix(Matrix *from, Matrix *to);
void mul_matrix(Matrix *a, Matrix *b, Matrix *to);
void translate(long *v, Matrix *m);
void translate_x(long x, Matrix *m);
void translate_y(long y, Matrix *m);
void translate_z(long z, Matrix *m);
void translate_by(long x, long y, long z, Matrix *m);
void translate_short(short *v, Matrix *m);
void rotate_x(short a, Matrix *m);
void rotate_y(short a, Matrix *m);
void rotate_z(short a, Matrix *m);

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
    copy_matrix(&identity, top_matrix);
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
    rotate_z(a[2], top_matrix);
    rotate_x(a[0], top_matrix);
    rotate_y(a[1], top_matrix);
}

void rotate_top_xyz(short *a)
{
    rotate_x(a[0], top_matrix);
    rotate_y(a[1], top_matrix);
    rotate_z(a[2], top_matrix);
}

void rotate_top_zyx(short *a)
{
    rotate_z(a[2], top_matrix);
    rotate_y(a[1], top_matrix);
    rotate_x(a[0], top_matrix);
}

void rotate_top(short a, int axis)
{
    switch (axis) {
    case 0:
        rotate_x(a, top_matrix);
        break;
    case 1:
        rotate_y(a, top_matrix);
        break;
    case 2:
        rotate_z(a, top_matrix);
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
    top_matrix++;
    copy_matrix(m, top_matrix);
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
    Matrix *p;
    long *table = SINES;
    int k = a & 0xfff;
    long s = table[k], c = (table + 0x400)[k];

    p = &r;
    (*p)[0] = 0x10000;
    (*p)[1] = 0;
    (*p)[2] = 0;
    (*p)[3] = 0;
    (*p)[4] = c;
    (*p)[5] = s;
    (*p)[6] = 0;
    (*p)[7] = -s;
    (*p)[8] = c;
    (*p)[9] = 0;
    (*p)[10] = 0;
    (*p)[11] = 0;
    copy_matrix(m, &old);
    mul_matrix(&r, &old, m);
}

void rotate_y(short a, Matrix *m)
{
    Matrix r, old;
    Matrix *p;
    long *table = SINES;
    int k = a & 0xfff;
    long s = table[k], c = (table + 0x400)[k];

    p = &r;
    (*p)[0] = c;
    (*p)[1] = 0;
    (*p)[2] = -s;
    (*p)[3] = 0;
    (*p)[4] = 0x10000;
    (*p)[5] = 0;
    (*p)[6] = s;
    (*p)[7] = 0;
    (*p)[8] = c;
    (*p)[9] = 0;
    (*p)[10] = 0;
    (*p)[11] = 0;
    copy_matrix(m, &old);
    mul_matrix(&r, &old, m);
}

void rotate_z(short a, Matrix *m)
{
    Matrix r, old;
    Matrix *p;
    long *table = SINES;
    int k = a & 0xfff;
    long s = table[k], c = (table + 0x400)[k];

    p = &r;
    (*p)[0] = c;
    (*p)[1] = s;
    (*p)[2] = 0;
    (*p)[3] = -s;
    (*p)[4] = c;
    (*p)[5] = 0;
    (*p)[6] = 0;
    (*p)[7] = 0;
    (*p)[8] = 0x10000;
    (*p)[9] = 0;
    (*p)[10] = 0;
    (*p)[11] = 0;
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
