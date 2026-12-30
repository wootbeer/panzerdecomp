/* 06023182: models are drawn by whichever processor is free: if the second one waits, it gets the matrix and what to do,
   and this one goes on; if not, this one draws. Then the light, turning points, which way a face looks, and the depth
   that a shape is sorted by. */

#include "drawing.h"

typedef long Matrix[12];
typedef struct { short x, y, z; } Point;
typedef struct { long at[3]; short x, y, flags, unknown_12; } Seen;     /* a point as the camera sees it; 1: near, 4, 8: outside */

/* a side of a model: the lowest three bits of the control are what VDP1 is to draw */
#define FACE unsigned short control, mode, colour, paint, address, size; Point normal; short corner[4]
typedef struct { FACE; } Face;
typedef struct { FACE; unsigned short shade[4]; } Shaded;       /* with the light of each corner */
typedef struct { FACE; Point normals[4]; } Round;               /* with where each corner looks */

typedef struct {
    unsigned short count, unknown_02;
    Point *points;                      /* 04 */
    unsigned short face_count, unknown_0a;
    void *faces;                        /* 0C */
} Model;

typedef struct { long control, turned, mode; } Extra;       /* what a command gets on top of the face's own */

typedef struct {
    void (*routine)();
    long a, b, c, d;
} Job;

typedef struct {
    long red, green, blue;              /* 00: of the light, to 31 */
    long dark_red, dark_green, dark_blue;       /* 0C: where it doesn't reach */
    Point from;                         /* 18 */
    Point seen_from;                    /* 1E: the same, turned as the model is */
} Light;

typedef struct { short count; Point *at; } Part;
typedef struct { long *x, *y, *z; short *turn_x, *turn_y, *turn_z; } Move;      /* any of them may be missing */
typedef struct Bone {
    long kind;
    long x, y, z;                       /* 04 */
    short turn[3];                      /* 10 */
    long depth, width;                  /* 18 */
    Model *model;                       /* 20 */
    struct Bone *child, *next;          /* 24 */
} Bone;

#define TIMER_STATUS (*(volatile unsigned char *)0xfffffe11)    /* 128: the second processor waits */
/* if it does, it's taken */
#define TAKE_SECOND() ((TIMER_STATUS & 128) == 128 ? (TIMER_STATUS = 0, 1) : 0)
#define CALL_SECOND (*(volatile unsigned short *)0x21000000)
#define UNCACHED 0x20000000

extern long *top_matrix;
extern Matrix second_matrix;
extern Seen seen[], second_seen[];
extern Job job;
extern Light light;
extern Matrix ram_06046154;
extern Point ram_060461B4;
void copy_matrix(long *from, long *to);
void push_matrix(void);
void pop_matrix(void);
void translate_top_y(long y);
void translate_top_x(long x);
void translate_top_z(long z);
void rotate_top_x(short a);
void rotate_top_y(short a);
void rotate_top_z(short a);
void rotate_top_zyx(short *a);
int is_in_view(long width, long depth);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void turn_point_near(Point *from, long *to, long *m);
void turn_direction(Point *from, Point *to, long *m);
long dot_point(Point *a, long *b);
long dot_points(Point *a, Point *b);
void project_06026858(Seen *p);
void draw_060207E8(Model *m);
void second_06021C84();
void draw_0602098C(Model *m);
void second_06021E30();
void draw_06020B0C(Model *m);
void second_06021FC0();
void draw_06020CF0(Model *m);
void second_0602219C();
void draw_06020EB2(Model *m);
void second_06022342();
void draw_06021096(Model *m, unsigned short a);
void second_0602252C();
void draw_06021278(Model *m, unsigned short a);
void second_06022714();
void draw_06021450(Model *m, unsigned short a);
void second_060228EC();
void draw_06021628(Model *m);
void second_06022AC4();
void draw_060217C0(Model *m, long a);
void second_06022C5C();
void draw_06021AC2(Model *m, long a, long b);
void second_06022F4E();
void second_06021E1C(Model *m);
void see_points(Point *p, int n, Seen *to);
void draw_0602194E(Face *f);
void second_06022DE2();
void set_light_from(Point *p);
int faces_us(Face *f, Seen *points);
int second_faces_us(Face *f, Seen *points);
int turn_face(Face *f, Seen *points, Point *normal);
int second_turn_face(Face *f, Seen *points, Point *normal);
void second_see_points(Point *p, int n, Seen *to);
int in_sight(Seen *points, Face *f, Extra *x);
int in_sight_turned(Seen *points, Face *f, Extra *x);
int line_in_sight(Seen *points, Face *f);
void put_picture(Command *c, Seen *points, Face *f, long *z, Extra *x);
void put_picture_060240E2(Command *c, Seen *points, Face *f, long *z, Extra *x);
void put_polygon(Command *c, Seen *points, Face *f, long *z);
void put_lit_polygon(Command *c, Seen *points, Face *f, long *z, Point *normal);
void put_line(Command *c, Seen *points, Face *f, long *z);
Shades *shade_corners(Round *f);
Shades *second_shade_corners(Round *f);
unsigned short shade_of(Point *normal);
long dot_points(Point *a, Point *b);
long fixed_mul(long a, long b);
unsigned short shade_colour(Point *normal, unsigned short colour);
void sort_by_mean(long *z);
void second_sort_by_mean(long *z);
void sort_by_far(long *z);
void second_sort_by_far(long *z);

/* a command has been written */
#define END_COMMAND(d, c) { \
    Drawn *to = d; \
    to->last = ((long)c - COMMANDS) >> 3; \
    to->commands++; \
}

/* the same where the list is at hand */
#define COUNT_COMMAND(to, c) { \
    to->last = ((long)c - COMMANDS) >> 3; \
    to->commands++; \
}

/* one shade for all four corners */
#define SHADE_COMMAND(d, c, s, a) { \
    s = --d->shades; \
    s->corner[0] = a; \
    s->corner[1] = a; \
    s->corner[2] = a; \
    s->corner[3] = a; \
    c->shading = (long)s >> 3; \
}

void draw_060207E8(Model *m)
{
    Extra x;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        sort_by_mean(depth);
    }
}

/* the points of a model alone */
#pragma inline(draw_points)
void draw_points(Model *m)
{
    see_points(m->points, m->count, seen);
}

void draw_0602098C(Model *m)
{
    Extra x;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        sort_by_mean(depth);
    }
}

void draw_06020B0C(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Shades *s;
    unsigned short a;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!turn_face(f, points, &normal)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            a = shade_of(&normal);
            put_picture(c, points, f, z, &x);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!turn_face(f, points, &normal)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_lit_polygon(c, points, f, z, &normal);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, z);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(z);
    }
}

void draw_06020CF0(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Round *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, z, &x);
            c->shading = (long)shade_corners(f) >> 3;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, z);
            c->shading = (long)shade_corners(f) >> 3;
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, z);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(z);
    }
}

void draw_06020EB2(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Shaded *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Shades *s;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, z, &x);
            s = --d->shades;
            s->corner[0] = f->shade[0];
            s->corner[1] = f->shade[3];
            s->corner[2] = f->shade[2];
            s->corner[3] = f->shade[1];
            c->shading = (long)s >> 3;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, z);
            s = --d->shades;
            s->corner[0] = f->shade[0];
            s->corner[1] = f->shade[3];
            s->corner[2] = f->shade[2];
            s->corner[3] = f->shade[1];
            c->shading = (long)s >> 3;
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, z);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(z);
    }
}

void draw_06021096(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(depth);
    }
}

void draw_06021278(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Round *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, depth, &x);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, depth);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, depth);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(depth);
    }
}

void draw_06021450(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Shaded *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, depth, &x);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, depth);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, depth);
            END_COMMAND(d, c)
            break;
        }
        sort_by_mean(depth);
    }
}

void draw_06021628(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        sort_by_far(depth);
    }
}

void draw_060217C0(Model *m, long a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, z, &x);
            c->colour += a;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, z);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, z);
            END_COMMAND(d, c)
            break;
        }
        sort_by_far(z);
    }
}

void draw_0602194E(Face *f)
{
    Extra x;
    long depth[4];
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = seen;

    d = &drawn;
    switch (f->control & 7) {
    case 2:
        if (!faces_us(f, points)) break;
        if (!in_sight(points, f, &x)) break;
        c = d->command++;
        put_picture(c, points, f, z, &x);
        END_COMMAND(d, c)
        sort_by_mean(z);
        break;
    case 4:
    case 5:
        if (!faces_us(f, points)) break;
        if (!in_sight(points, f, &x)) break;
        c = d->command++;
        put_polygon(c, points, f, z);
        END_COMMAND(d, c)
        sort_by_mean(z);
        break;
    case 6:
        if (!line_in_sight(points, f)) break;
        c = d->command++;
        put_line(c, points, f, z);
        END_COMMAND(d, c)
        sort_by_mean(z);
        break;
    }
}

void draw_06021AC2(Model *m, long a, long b)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long more;
    Seen *points = seen;

    see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &drawn;
    for (; n > 0; n--, f++) {
        switch (f->mode & 56) {
        case 8:
            more = a;
            break;
        case 32:
            more = b;
            break;
        default:
            more = 0;
            break;
        }
        switch (f->control & 7) {
        case 2:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            c->colour += more;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        }
        sort_by_far(depth);
    }
}

void second_06021C84(Model *m)
{
    Extra x;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        second_sort_by_mean(depth);
    }
}

/* the points of a model alone */
void second_06021E1C(Model *m)
{
    second_see_points(m->points, m->count, second_seen);
}

void second_06021E30(Model *m)
{
    Extra x;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        second_sort_by_mean(depth);
    }
}

void second_06021FC0(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Shades *s;
    unsigned short a;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_turn_face(f, points, &normal)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            a = shade_of(&normal);
            put_picture(c, points, f, z, &x);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_turn_face(f, points, &normal)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_lit_polygon(c, points, f, z, &normal);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, z);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(z);
    }
}

void second_0602219C(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Round *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, z, &x);
            c->shading = (long)second_shade_corners(f) >> 3;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, z);
            c->shading = (long)second_shade_corners(f) >> 3;
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, z);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(z);
    }
}

void second_06022342(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Shaded *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Shades *s;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, z, &x);
            s = --d->shades;
            s->corner[0] = f->shade[0];
            s->corner[1] = f->shade[3];
            s->corner[2] = f->shade[2];
            s->corner[3] = f->shade[1];
            c->shading = (long)s >> 3;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, z);
            s = --d->shades;
            s->corner[0] = f->shade[0];
            s->corner[1] = f->shade[3];
            s->corner[2] = f->shade[2];
            s->corner[3] = f->shade[1];
            c->shading = (long)s >> 3;
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, z);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(z);
    }
}

void second_0602252C(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            c->mode |= 4;
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(depth);
    }
}

void second_06022714(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Round *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, depth, &x);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, depth);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, depth);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(depth);
    }
}

void second_060228EC(Model *m, unsigned short a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Shaded *f;
    Command *c;
    Drawn *d;
    Shades *s;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_picture(c, points, (Face *)f, depth, &x);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us((Face *)f, points)) continue;
            if (!in_sight(points, (Face *)f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, (Face *)f, depth);
            SHADE_COMMAND(d, c, s, a)
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, (Face *)f)) continue;
            c = d->command++;
            put_line(c, points, (Face *)f, depth);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_mean(depth);
    }
}

void second_06022AC4(Model *m)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        Drawn *to = d;

        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, depth, &x);
            COUNT_COMMAND(to, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            COUNT_COMMAND(to, c)
            break;
        }
        second_sort_by_far(depth);
    }
}

void second_06022C5C(Model *m, long a)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight_turned(points, f, &x)) continue;
            c = d->command++;
            put_picture_060240E2(c, points, f, z, &x);
            c->colour += a;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, z);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, z);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_far(z);
    }
}

void second_06022DE2(Face *f)
{
    Extra x;
    long depth[4];
    Command *c;
    Drawn *d;
    long *z = depth;
    Seen *points = second_seen;

    d = &second_drawn;
    switch (f->control & 7) {
    case 2:
        if (!second_faces_us(f, points)) break;
        if (!in_sight(points, f, &x)) break;
        c = d->command++;
        put_picture(c, points, f, z, &x);
        END_COMMAND(d, c)
        second_sort_by_mean(z);
        break;
    case 4:
    case 5:
        if (!second_faces_us(f, points)) break;
        if (!in_sight(points, f, &x)) break;
        c = d->command++;
        put_polygon(c, points, f, z);
        END_COMMAND(d, c)
        second_sort_by_mean(z);
        break;
    case 6:
        if (!line_in_sight(points, f)) break;
        c = d->command++;
        put_line(c, points, f, z);
        END_COMMAND(d, c)
        second_sort_by_mean(z);
        break;
    }
}

void second_06022F4E(Model *m, long a, long b)
{
    Extra x;
    Point normal;
    long depth[4];
    int n;
    Face *f;
    Command *c;
    Drawn *d;
    long more;
    Seen *points = second_seen;

    second_see_points(m->points, m->count, points);
    n = m->face_count;
    f = m->faces;
    d = &second_drawn;
    for (; n > 0; n--, f++) {
        switch (f->mode & 56) {
        case 8:
            more = a;
            break;
        case 32:
            more = b;
            break;
        default:
            more = 0;
            break;
        }
        switch (f->control & 7) {
        case 2:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_picture(c, points, f, depth, &x);
            c->colour += more;
            END_COMMAND(d, c)
            break;
        case 4:
        case 5:
            if (!second_faces_us(f, points)) continue;
            if (!in_sight(points, f, &x)) continue;
            c = d->command++;
            put_polygon(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        case 6:
            if (!line_in_sight(points, f)) continue;
            c = d->command++;
            put_line(c, points, f, depth);
            END_COMMAND(d, c)
            break;
        }
        second_sort_by_far(depth);
    }
}

#pragma inline(set_light, set_dark)
void set_light(long red, long green, long blue);
void set_dark(long red, long green, long blue);

void set_usual_light(void)
{
    set_light(16, 16, 16);
    set_dark(8, 8, 8);
    set_light_from(&ram_060461B4);
}

/* the points of a model alone, by the second processor if it is free */
int share_points(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_points(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06021E1C;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023182(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_060207E8(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06021C84;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023208(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_0602098C(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06021E30;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023288(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06020B0C(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06021FC0;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023308(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06020CF0(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_0602219C;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023388(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06020EB2(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022342;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023408(Model *m, unsigned short a)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06021096(m, a);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_0602252C;
    j->a = (long)m;
    j->b = a;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023496(Model *m, unsigned short a)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06021278(m, a);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022714;
    j->a = (long)m;
    j->b = a;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023526(Model *m, unsigned short a)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06021450(m, a);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_060228EC;
    j->a = (long)m;
    j->b = a;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_060235B6(Model *m)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06021628(m);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022AC4;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_06023638(Model *m, long a)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_060217C0(m, a);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022C5C;
    j->a = (long)m;
    j->b = a;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_060236BE(Model *m, long a, long b)
{
    Job *j;

    if (!TAKE_SECOND()) {
        draw_06021AC2(m, a, b);
        return 0;
    }
    copy_matrix(top_matrix, second_matrix);
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022F4E;
    j->a = (long)m;
    j->b = a;
    j->c = b;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

/* a creature's bones, each with what hangs from it: a move or the bone itself says where it is, the points of its parts are turned
   for others to use, and its model is drawn if it can be seen */
void draw_0602374C(register Bone *b, register Move **move, register int now, register Part **parts, register long ***places, register unsigned short **shades)
{
    push_matrix();
    if (*move) {
        if ((*move)->x == 0) translate_top_x(b->x);
        else translate_top_x((*move)->x[now]);
        if ((*move)->y == 0) translate_top_y(b->y);
        else translate_top_y((*move)->y[now]);
        if ((*move)->z == 0) translate_top_z(b->z);
        else translate_top_z((*move)->z[now]);
        if ((*move)->turn_z == 0) rotate_top_z(b->turn[2]);
        else rotate_top_z((*move)->turn_z[now]);
        if ((*move)->turn_y == 0) rotate_top_y(b->turn[1]);
        else rotate_top_y((*move)->turn_y[now]);
        if ((*move)->turn_x == 0) rotate_top_x(b->turn[0]);
        else rotate_top_x((*move)->turn_x[now]);
    } else {
        translate_top_x(b->x);
        translate_top_y(b->y);
        translate_top_z(b->z);
        rotate_top_zyx(b->turn);
    }
    if (*parts) {
        Point *from = (*parts)->at;
        long *to = **places;
        long *m = top_matrix;
        int n = (*parts)->count;

        for (; n > 0; n--) {
            turn_point_near(from, to, m);
            from++;
            to += 3;
        }
        (*parts)++;
        (*places)++;
    }
    if (is_in_view(b->width, b->depth)) {
        if (*shades == 0 || (**shades & 0x8000) == 0) {
            switch (b->kind) {
            case 0:
                share_06023182(b->model);
                break;
            case 1:
                share_06023288(b->model);
                break;
            case 2:
                share_06023308(b->model);
                break;
            case 3:
                share_06023388(b->model);
                break;
            case 6:
                break;
            case 7:
                break;
            }
        } else {
            switch (b->kind) {
            case 0:
            case 1:
                share_06023408(b->model, **shades);
                break;
            case 2:
                share_06023496(b->model, **shades);
                break;
            case 3:
                share_06023526(b->model, **shades);
                break;
            case 6:
                break;
            case 7:
                break;
            }
        }
    }
    if (b->child) {
        if (*shades) (*shades)++;
        if (*move) (*move)++;
        draw_0602374C(b->child, move, now, parts, places, shades);
    }
    pop_matrix();
    if (b->next) {
        if (*shades) (*shades)++;
        if (*move) (*move)++;
        draw_0602374C(b->next, move, now, parts, places, shades);
    }
}

void turn_light(short x, short y)
{
    Matrix m;

    copy_matrix(ram_06046154, m);
    rotate_x(x, m);
    rotate_y(y, m);
    turn_direction(&ram_060461B4, &light.from, m);
}

void set_light_from(Point *p)
{
    light.from.x = p->x;
    light.from.y = p->y;
    light.from.z = p->z;
}

void set_light_colour(unsigned short c)
{
    light.red = c & 31;
    light.green = c >> 5 & 31;
    light.blue = c >> 10 & 31;
}

void set_light(long red, long green, long blue)
{
    light.red = red;
    light.green = green;
    light.blue = blue;
}

void set_dark_colour(unsigned short c)
{
    light.dark_red = c & 31;
    light.dark_green = c >> 5 & 31;
    light.dark_blue = c >> 10 & 31;
}

void set_dark(long red, long green, long blue)
{
    light.dark_red = red;
    light.dark_green = green;
    light.dark_blue = blue;
}

void see_points(Point *p, int n, Seen *to)
{
    int i;

    i = n;
    while (i > 0) {
        turn_point_near(p, to->at, top_matrix);
        project_06026858(to);
        i--;
        p++;
        to++;
    }
}

/* the second processor's own: it has to forget what it had of the matrix first */
void second_see_points(Point *p, int n, Seen *to)
{
    int i;
    unsigned long at, end;

    at = (unsigned long)second_matrix | 0x40000000;
    end = at + sizeof(Matrix);
    at &= ~15;
    do {
        *(long *)at = 0;
        at += 16;
    } while (at < end);
    i = n;
    while (i > 0) {
        turn_point_near(p, to->at, second_matrix);
        project_06026858(to);
        i--;
        p++;
        to++;
    }
}

/* does the face look this way? */
int faces_us(Face *f, Seen *points)
{
    Point p;

    turn_direction(&f->normal, &p, top_matrix);
    if (dot_point(&p, points[f->corner[0]].at) > 0) return 0;
    return 1;
}

int second_faces_us(Face *f, Seen *points)
{
    Point p;

    turn_direction(&f->normal, &p, second_matrix);
    if (dot_point(&p, points[f->corner[0]].at) > 0) return 0;
    return 1;
}

/* the same, and the normal is wanted */
int turn_face(Face *f, Seen *points, Point *normal)
{
    turn_direction(&f->normal, normal, top_matrix);
    if (dot_point(normal, points[f->corner[0]].at) > 0) return 0;
    return 1;
}

int second_turn_face(Face *f, Seen *points, Point *normal)
{
    turn_direction(&f->normal, normal, second_matrix);
    if (dot_point(normal, points[f->corner[0]].at) > 0) return 0;
    return 1;
}

/* is any of the four corners to be seen? */
int in_sight(Seen *points, Face *f, Extra *x)
{
    long flags[4];

    flags[0] = points[f->corner[0]].flags;
    flags[1] = points[f->corner[1]].flags;
    flags[2] = points[f->corner[2]].flags;
    flags[3] = points[f->corner[3]].flags;
    if (flags[0] & 4 || flags[1] & 4 || flags[2] & 4 || flags[3] & 4) return 0;
    if (flags[0] & flags[1] & flags[2] & flags[3] & 8) return 0;
    x->mode = 0x1000;
    x->control = x->turned = 0;
    if (flags[0] & flags[1] & flags[2] & flags[3] & 1) return 0;
    else x->mode |= 0x800;
    return 1;
}

/* the same, but a picture is turned so that it doesn't begin with a corner that is off the screen */
int in_sight_turned(Seen *points, Face *f, Extra *x)
{
    long flags[4];

    flags[0] = points[f->corner[0]].flags;
    flags[1] = points[f->corner[1]].flags;
    flags[2] = points[f->corner[2]].flags;
    flags[3] = points[f->corner[3]].flags;
    if (flags[0] & 4 || flags[1] & 4 || flags[2] & 4 || flags[3] & 4) return 0;
    if (flags[0] & flags[1] & flags[2] & flags[3] & 8) return 0;
    x->mode = 0x1000;
    x->control = x->turned = 0;
    if (!(flags[0] & 1 | flags[1] & 1 | flags[2] & 1 | flags[3] & 1)) {
        x->mode |= 0x800;
    } else if (flags[0] & 1) {
        x->control = 32;
        x->turned++;
        if (flags[1] & 1) {
            x->control = 48;
            x->turned++;
            if (flags[2] & 1) {
                x->control = 16;
                x->turned++;
                if (flags[3] & 1) return 0;
            }
        }
    }
    return 1;
}

/* Sega's forgets to say yes: the caller gets whatever was in the register, the flags both ends have */
int line_in_sight(Seen *points, Face *f)
{
    long flags[2];

    flags[0] = points[f->corner[0]].flags;
    flags[1] = points[f->corner[1]].flags;
    if (flags[0] & 4 || flags[1] & 4) return 0;
    if (flags[0] & flags[1] & 8) return 0;
    if (flags[0] & 1 | flags[1] & 1) return 0;
}

void put_picture(Command *c, Seen *points, Face *f, long *z, Extra *x)
{
    short *corner = f->corner;

    c->control = f->control | x->control;
    c->mode = f->mode | x->mode;
    c->colour = f->colour;
    c->address = f->address;
    c->size = f->size;
    c->xa = points[*corner].x;
    c->ya = -points[*corner].y;
    z[0] = points[*corner++].at[2];
    c->xd = points[*corner].x;
    c->yd = -points[*corner].y;
    z[3] = points[*corner++].at[2];
    c->xc = points[*corner].x;
    c->yc = -points[*corner].y;
    z[2] = points[*corner++].at[2];
    c->xb = points[*corner].x;
    c->yb = -points[*corner].y;
    z[1] = points[*corner].at[2];
}

/* turned: which corner of the picture comes first */
void put_picture_060240E2(Command *c, Seen *points, Face *f, long *z, Extra *x)
{
    short *corner = f->corner;

    c->control = f->control | x->control;
    c->mode = f->mode | x->mode;
    c->colour = f->colour;
    c->address = f->address;
    c->size = f->size;
    switch (x->turned) {
    case 0:
        c->xa = points[*corner].x;
        c->ya = -points[*corner].y;
        z[0] = points[*corner++].at[2];
        c->xd = points[*corner].x;
        c->yd = -points[*corner].y;
        z[3] = points[*corner++].at[2];
        c->xc = points[*corner].x;
        c->yc = -points[*corner].y;
        z[2] = points[*corner++].at[2];
        c->xb = points[*corner].x;
        c->yb = -points[*corner].y;
        z[1] = points[*corner].at[2];
        break;
    case 1:
        c->xd = points[*corner].x;
        c->yd = -points[*corner].y;
        z[0] = points[*corner++].at[2];
        c->xa = points[*corner].x;
        c->ya = -points[*corner].y;
        z[3] = points[*corner++].at[2];
        c->xb = points[*corner].x;
        c->yb = -points[*corner].y;
        z[2] = points[*corner++].at[2];
        c->xc = points[*corner].x;
        c->yc = -points[*corner].y;
        z[1] = points[*corner].at[2];
        break;
    case 2:
        c->xc = points[*corner].x;
        c->yc = -points[*corner].y;
        z[0] = points[*corner++].at[2];
        c->xb = points[*corner].x;
        c->yb = -points[*corner].y;
        z[3] = points[*corner++].at[2];
        c->xa = points[*corner].x;
        c->ya = -points[*corner].y;
        z[2] = points[*corner++].at[2];
        c->xd = points[*corner].x;
        c->yd = -points[*corner].y;
        z[1] = points[*corner].at[2];
        break;
    case 3:
        c->xb = points[*corner].x;
        c->yb = -points[*corner].y;
        z[0] = points[*corner++].at[2];
        c->xc = points[*corner].x;
        c->yc = -points[*corner].y;
        z[3] = points[*corner++].at[2];
        c->xd = points[*corner].x;
        c->yd = -points[*corner].y;
        z[2] = points[*corner++].at[2];
        c->xa = points[*corner].x;
        c->ya = -points[*corner].y;
        z[1] = points[*corner].at[2];
        break;
    }
}

void put_polygon(Command *c, Seen *points, Face *f, long *z)
{
    short *corner = f->corner;

    c->control = f->control;
    c->mode = f->mode;
    c->colour = f->paint;
    c->xa = points[*corner].x;
    c->ya = -points[*corner].y;
    z[0] = points[*corner++].at[2];
    c->xd = points[*corner].x;
    c->yd = -points[*corner].y;
    z[3] = points[*corner++].at[2];
    c->xc = points[*corner].x;
    c->yc = -points[*corner].y;
    z[2] = points[*corner++].at[2];
    c->xb = points[*corner].x;
    c->yb = -points[*corner].y;
    z[1] = points[*corner].at[2];
}

/* with the light it gets */
void put_lit_polygon(Command *c, Seen *points, Face *f, long *z, Point *normal)
{
    short *corner = f->corner;

    c->control = f->control;
    c->mode = f->mode;
    c->colour = shade_colour(normal, f->paint);
    c->xa = points[*corner].x;
    c->ya = -points[*corner].y;
    z[0] = points[*corner++].at[2];
    c->xd = points[*corner].x;
    c->yd = -points[*corner].y;
    z[3] = points[*corner++].at[2];
    c->xc = points[*corner].x;
    c->yc = -points[*corner].y;
    z[2] = points[*corner++].at[2];
    c->xb = points[*corner].x;
    c->yb = -points[*corner].y;
    z[1] = points[*corner].at[2];
}

void put_line(Command *c, Seen *points, Face *f, long *z)
{
    short *corner = f->corner;

    c->control = f->control;
    c->mode = f->mode;
    c->colour = f->paint;
    c->xa = points[*corner].x;
    c->ya = -points[*corner].y;
    z[0] = points[*corner++].at[2];
    c->xb = points[*corner].x;
    c->yb = -points[*corner].y;
    z[1] = points[*corner].at[2];
    z[3] = z[2] = z[1];
}

void sort_by_mean(long *z)
{
    long d = z[0] + z[1] + z[2] + z[3] >> 6;
    Entry *n;

    n = drawn.next;
    n->depth = d;
    n->first = drawn.last;
    n->last = drawn.last;
    drawn.next++;
    drawn.count++;
}

void second_sort_by_mean(long *z)
{
    long d = z[0] + z[1] + z[2] + z[3] >> 6;
    Entry *n;

    n = second_drawn.next;
    n->depth = d;
    n->first = second_drawn.last;
    n->last = second_drawn.last;
    second_drawn.next++;
    second_drawn.count++;
}

void sort_by_far(long *z)
{
    long a, b;
    Entry *n;

    a = z[0];
    b = z[1];
    if (a > b) b = a;
    a = z[2];
    if (b > a) b = b;
    else b = a;
    a = z[3];
    if (b > a) a = b;
    n = drawn.next;
    n->depth = a >> 4;
    n->first = drawn.last;
    n->last = drawn.last;
    drawn.next++;
    drawn.count++;
}

void second_sort_by_far(long *z)
{
    long a, b;
    Entry *n;

    a = z[0];
    b = z[1];
    if (a > b) b = a;
    a = z[2];
    if (b > a) b = b;
    else b = a;
    a = z[3];
    if (b > a) a = b;
    n = second_drawn.next;
    n->depth = a >> 4;
    n->first = second_drawn.last;
    n->last = second_drawn.last;
    second_drawn.next++;
    second_drawn.count++;
}

void sort_by_near(long *z)
{
    long a, b;
    Entry *n;

    a = z[0];
    b = z[1];
    if (a < b) b = a;
    a = z[2];
    if (b < a) b = b;
    else b = a;
    a = z[3];
    if (b < a) a = b;
    n = drawn.next;
    n->depth = a >> 4;
    n->first = drawn.last;
    n->last = drawn.last;
    drawn.next++;
    drawn.count++;
}

void second_sort_by_near(long *z)
{
    long a, b;
    Entry *n;

    a = z[0];
    b = z[1];
    if (a < b) b = a;
    a = z[2];
    if (b < a) b = b;
    else b = a;
    a = z[3];
    if (b < a) a = b;
    n = second_drawn.next;
    n->depth = a >> 4;
    n->first = second_drawn.last;
    n->last = second_drawn.last;
    second_drawn.next++;
    second_drawn.count++;
}

/* the light on each corner of a round face */
Shades *shade_corners(Round *f)
{
    Point turned[4];
    Shades *s;
    long *m = top_matrix;
    int i;

    s = --drawn.shades;
    turn_direction(&f->normals[0], &turned[0], m);
    turn_direction(&f->normals[1], &turned[3], m);
    turn_direction(&f->normals[2], &turned[2], m);
    turn_direction(&f->normals[3], &turned[1], m);
    for (i = 3; i >= 0; i--) s->corner[i] = shade_of(&turned[i]);
    return s;
}

Shades *second_shade_corners(Round *f)
{
    Point turned[4];
    Shades *s;
    long *m = second_matrix;
    int i;

    s = --second_drawn.shades;
    turn_direction(&f->normals[0], &turned[0], m);
    turn_direction(&f->normals[1], &turned[3], m);
    turn_direction(&f->normals[2], &turned[2], m);
    turn_direction(&f->normals[3], &turned[1], m);
    for (i = 3; i >= 0; i--) s->corner[i] = shade_of(&turned[i]);
    return s;
}

/* no more than there is */
#pragma inline(top_of)
static long top_of(long n) { return n > 31 ? 31 : n; }

/* the light on what looks that way, as a colour */
unsigned short shade_of(Point *normal)
{
    long d, x;
    short r, g, b;

    if ((x = dot_points(normal, &light.from)) > 0) d = 0;
    else d = -x;
    r = fixed_mul(light.red, d);
    g = fixed_mul(light.green, d);
    b = fixed_mul(light.blue, d);
    r = top_of(r + light.dark_red);
    g = top_of(g + light.dark_green);
    b = top_of(b + light.dark_blue);
    return b << 10 | g << 5 | r | 0x8000;
}

/* 06024B6C: a colour in the light: what faces away from it gets only the little that's everywhere */
unsigned short shade_colour(Point *normal, unsigned short colour)
{
    long facing;
    unsigned short c;
    long red, green, blue;
    long lit_red, lit_green, lit_blue;
    long s, t, u;
    long r, g, b;

    facing = dot_points(normal, &light.from);
    if (facing > 0) facing = 0;
    red = colour & 31;
    green = colour >> 5 & 31;
    blue = colour >> 10 & 31;
    red = red * light.red >> 5;
    green = green * light.green >> 5;
    blue = blue * light.blue >> 5;
    lit_red = fixed_mul(red, -facing);
    lit_green = fixed_mul(green, -facing);
    lit_blue = fixed_mul(blue, -facing);
    s = lit_red + light.dark_red;
    r = s > 31 ? 31 : s;
    t = lit_green + light.dark_green;
    g = t > 31 ? 31 : t;
    u = lit_blue + light.dark_blue;
    b = u > 31 ? 31 : u;
    c = b << 10 | g << 5 | r | 0x8000;
    if (c == 0x7ffe || c == 0xfffe) return 0x83e0;
    return b << 10 | g << 5 | r | 0x8000;
}

/* the same, but if it's to be the second one it is waited for */
void draw_or_wait(Face *f, int second)
{
    Job *j;

    if (second == 0) {
        draw_0602194E(f);
        return;
    }
    while (!TAKE_SECOND()) ;
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022DE2;
    j->a = (long)f;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
}
