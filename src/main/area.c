/* 06006F44, 0600763E */
#include "drawing.h"
/* corners are pairs of x and y */
typedef struct { short x, y; } Corner;
typedef struct { short x0, y0, x1, y1, x2, y2; } Triangle;

extern long text_x, text_y;
extern char ram_0603E840[], ram_0603E854[], ram_0603E864[];
void print_060274F4(char *s, ...);
void clip_06007070(int n, Corner *from, int *count, Corner *to);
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
            clip_06007070(4, (Corner *)&c->xa, &n, corners);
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
