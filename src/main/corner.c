/* 0603146C: a flat thing's four corners: where they are on the screen */
typedef long Matrix[12];

extern Matrix *top_matrix;
void transform_0601F2BC(long *v, long *to, Matrix *m);
int see_point(long *v, short *to);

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
