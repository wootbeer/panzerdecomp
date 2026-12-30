/* 06015100: which way, and for how many pictures, something has to fly to be somewhere in time. */
typedef struct {
    long at[3], step[3];                /* 00 */
    long speed;                         /* 18 */
} Flight;

long fixed_mul(long a, long b);
long fixed_div(long a, long b);
long square_root(long x);

/* extra: what it moves by anyway */
typedef struct { char unknown_00[48]; long speed[3]; } Ground;
extern Ground ram_0607CF48;
extern long ram_0607FB70[3];
#define SQUARE(v, x) (v = x, fixed_mul(v, v))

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

/* 0601BF1C: how something must go to reach the dragon with this speed, and with what goes by. 0: it's there */
int aim_0601BF1C(long *from, long speed, long *to)
{
    long d[3];
    long time;
    long v[3];

    d[0] = ram_0607FB70[0] - from[0];
    d[1] = ram_0607FB70[1] - from[1];
    d[2] = ram_0607FB70[2] - from[2];
    time = fixed_div(square_root(SQUARE(v[0], d[0]) + SQUARE(v[1], d[1]) + SQUARE(v[2], d[2])), speed) + 0xffff & 0xffff0000;
    if (time == 0) return 0;
    to[0] = fixed_div(d[0], time) + ram_0607CF48.speed[0];
    to[1] = fixed_div(d[1], time) + ram_0607CF48.speed[1];
    to[2] = fixed_div(d[2], time) + ram_0607CF48.speed[2];
    return 1;
}
