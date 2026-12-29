/* 0600763E */
/* corners are pairs of x and y */
typedef struct { short x, y; } Corner;
typedef struct { short x0, y0, x1, y1, x2, y2; } Triangle;

int abs(int n);
int area();

/* of a shape without dents, as a fan of triangles */
int area_of_shape(int n, Corner *corners)
{
    Triangle p, *to;
    Corner *first, *last;
    Triangle *from;
    int sum = 0;

    if (n < 3) return 0;
    n -= 3;
    to = &p;
    first = corners;
    last = corners + n;
    while (last >= corners) {
        to->x0 = first->x;
        to->y0 = first->y;
        to->x1 = last[1].x;
        from = (Triangle *)last;
        to->y1 = from->y1;
        to->x2 = from->x2;
        to->y2 = from->y2;
        sum += area(&p);
        last--;
    }
    return sum;
}

/* of a triangle */
int area(Triangle *t)
{
    Triangle *p;
    int n;

    n = ((p = t)->y1 - p->y2) * (p->x0 - p->x2) - (p->x1 - p->x2) * (p->y0 - p->y2);
    n /= 2;
    return abs(n);
}
