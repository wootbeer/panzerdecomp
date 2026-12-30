/* 06015100: which way, and for how many pictures, something has to fly to be somewhere in time. */
typedef struct {
    long at[3], step[3];                /* 00 */
    long speed;                         /* 18 */
} Flight;

long fixed_mul(long a, long b);
long fixed_div(long a, long b);
long square_root(long x);

/* extra: what it moves by anyway */
int aim_06015100(Flight *f, long *to, long *extra)
{
    long x = to[0] - f->at[0], y = to[1] - f->at[1], z = to[2] - f->at[2];
    long n;

    n = square_root(fixed_mul(x, x) + fixed_mul(y, y) + fixed_mul(z, z));
    n = (fixed_div(n, f->speed) + 0xffff) & 0xffff0000;      /* whole pictures */
    if (n == 0) return 0;
    f->step[0] = extra[0] + fixed_div(x, n);
    f->step[1] = extra[1] + fixed_div(y, n);
    f->step[2] = extra[2] + fixed_div(z, n);
    return 1;
}
