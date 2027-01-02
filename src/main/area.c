/* 06006F44 */
#include "drawing.h"
/* corners are pairs of x and y */
typedef struct { short x, y; } Corner;
typedef struct { short n; } Pair[2];        /* each copied as a structure of its own */
typedef struct { short x0, y0, x1, y1, x2, y2; } Triangle;

extern long text_x, text_y;
extern char ram_0603E840[], ram_0603E854[], ram_0603E864[];
void print_060274F4(char *s, ...);
int clip_06007070(int n, Pair *from, int *count, Pair *to);
int area_of_shape(int n, Corner *corners);
int abs(int n);
int area();

/* 06006F44: how large all that VDP1 draws is, whole and what's on the screen, for whoever made the game */
void show_areas(void)
{
    Corner corners[8];
    long whole = 0, seen = 0, count = 0;
    int n;
    Command *c;

    c = COMMAND(0);
    text_x = 10;
    text_y = 12;
    print_060274F4(ram_0603E840, c);
    while ((c->control & 0x8000) == 0) {
        if ((c->control & 15) == 2) {
            clip_06007070(4, (Pair *)&c->xa, &n, (Pair *)corners);
            whole += area_of_shape(4, (Corner *)&c->xa);
            seen += area_of_shape(n, corners);
            count++;
        }
        switch (c->control & 0x7000) {
        case 0:
            c++;
            break;
        case 0x1000:
            c = COMMAND(c->link);
            break;
        default:
            c = COMMAND(0);
    text_x = 10;
            text_y = 12;
            print_060274F4(ram_0603E854);
            while (1) ;
        }
    }
    c = COMMAND(0);
    text_x = 10;
    text_y = 12;
    print_060274F4(ram_0603E864, whole, count);
    c = COMMAND(0);
    text_x = 10;
    text_y = 13;
    print_060274F4(ram_0603E864, seen, count);
}

/* 06007070: cuts what is outside the screen off a shape, one side after the other: is the number of corners the same? */
int clip_06007070(int n, Pair *from, int *count, Pair *to)
{
    Pair work[8];
    int i, next, out;

    *count = n;
    out = 0;
    for (i = 0; i < *count; i++) {
        work[i][0] = from[i][0];
        work[i][1] = from[i][1];
    }
    for (i = 0, next = 1; i < *count; i++, next = (i + 1) % *count) {
        if (work[i][0].n <= 160) {
            if (work[next][0].n <= 160) {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
            } else {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
                out++;
                to[out][0].n = 160;
                to[out][1].n = (work[next][1].n - work[i][1].n) * (160 - work[i][0].n) / (work[next][0].n - work[i][0].n) + work[i][1].n;
            }
            out++;
        } else if (work[next][0].n > 160) ;
        else {
            to[out][0].n = 160;
            to[out][1].n = (work[next][1].n - work[i][1].n) * (160 - work[i][0].n) / (work[next][0].n - work[i][0].n) + work[i][1].n;
            out++;
        }
    }
    *count = out;
    out = 0;
    for (i = 0; i < *count; i++) {
        work[i][0] = to[i][0];
        work[i][1] = to[i][1];
    }
    for (i = 0, next = 1; i < *count; i++, next = (i + 1) % *count) {
        if (work[i][0].n >= -160) {
            if (work[next][0].n >= -160) {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
            } else {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
                out++;
                to[out][0].n = -160;
                to[out][1].n = (work[next][1].n - work[i][1].n) * (-160 - work[i][0].n) / (work[next][0].n - work[i][0].n) + work[i][1].n;
            }
            out++;
        } else if (work[next][0].n < -160) ;
        else {
            to[out][0].n = -160;
            to[out][1].n = (work[next][1].n - work[i][1].n) * (-160 - work[i][0].n) / (work[next][0].n - work[i][0].n) + work[i][1].n;
            out++;
        }
    }
    *count = out;
    out = 0;
    for (i = 0; i < *count; i++) {
        work[i][0] = to[i][0];
        work[i][1] = to[i][1];
    }
    for (i = 0, next = 1; i < *count; i++, next = (i + 1) % *count) {
        if (work[i][1].n <= 112) {
            if (work[next][1].n <= 112) {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
            } else {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
                out++;
                to[out][0].n = (work[next][0].n - work[i][0].n) * (112 - work[i][1].n) / (work[next][1].n - work[i][1].n) + work[i][0].n;
                to[out][1].n = 112;
            }
            out++;
        } else if (work[next][1].n > 112) ;
        else {
            to[out][1].n = 112;
            to[out][0].n = (work[next][0].n - work[i][0].n) * (112 - work[i][1].n) / (work[next][1].n - work[i][1].n) + work[i][0].n;
            out++;
        }
    }
    *count = out;
    out = 0;
    for (i = 0; i < *count; i++) {
        work[i][0] = to[i][0];
        work[i][1] = to[i][1];
    }
    for (i = 0, next = 1; i < *count; i++, next = (i + 1) % *count) {
        if (work[i][1].n >= -112) {
            if (work[next][1].n >= -112) {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
            } else {
                to[out][0] = work[i][0];
                to[out][1] = work[i][1];
                out++;
                to[out][1].n = -112;
                to[out][0].n = (work[next][0].n - work[i][0].n) * (-112 - work[i][1].n) / (work[next][1].n - work[i][1].n) + work[i][0].n;
            }
            out++;
        } else if (work[next][1].n < -112) ;
        else {
            to[out][1].n = -112;
            to[out][0].n = (work[next][0].n - work[i][0].n) * (-112 - work[i][1].n) / (work[next][1].n - work[i][1].n) + work[i][0].n;
            out++;
        }
    }
    return (*count = out) == n;
}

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
