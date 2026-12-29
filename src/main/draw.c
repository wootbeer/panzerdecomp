/* 06023182: models are drawn by whichever processor is free: if the second one waits, it gets the matrix and what to do,
   and this one goes on; if not, this one draws. Then the light, turning points, which way a face looks, and the depth
   that a shape is sorted by. */

typedef long Matrix[12];
typedef struct { short x, y, z; } Point;
typedef struct { unsigned short count, unknown_02; Point *points; } Model;
typedef struct { long at[3], unknown_0c[2]; } Seen;             /* a point as the camera sees it */
typedef struct { short unknown_00[6]; Point normal; short corner; } Face;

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

typedef struct { char *shape; short depth, a, b, unknown_0a; } Entry;
typedef struct {
    char unknown_00[14];
    short kind;                         /* 0E */
    char unknown_10[12];
    short count;                        /* 1C */
    short unknown_1e;
    Entry *next;                        /* 20 */
} Sorting;                              /* a processor's */

#define TIMER_STATUS (*(volatile unsigned char *)0xfffffe11)    /* 128: the second processor waits */
/* if it does, it's taken */
#define TAKE_SECOND() ((TIMER_STATUS & 128) == 128 ? (TIMER_STATUS = 0, 1) : 0)
#define CALL_SECOND (*(volatile unsigned short *)0x21000000)
#define UNCACHED 0x20000000

extern long *top_matrix;
extern Matrix second_matrix;
extern Seen seen[];
extern Job job;
extern Light light;
extern Sorting sorting, second_sorting;
extern Matrix ram_06046154;
extern Point ram_060461B4;
void copy_matrix(long *from, long *to);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void turn_point_near(Point *from, long *to, long *m);
void turn_direction(Point *from, Point *to, long *m);
long dot_point(Point *a, long *b);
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
void draw_060217C0(Model *m, void * a);
void second_06022C5C();
void draw_06021AC2(Model *m, void *a, void *b);
void second_06022F4E();
void second_06021E1C(Model *m);
void see_points(Point *p, int n, Seen *to);
void draw_0602194E(Model *m);
void second_06022DE2();
void set_light_from(Point *p);

#pragma inline(set_light, set_dark)
void set_light(long red, long green, long blue)
{
    light.red = red;
    light.green = green;
    light.blue = blue;
}

void set_dark(long red, long green, long blue)
{
    light.dark_red = red;
    light.dark_green = green;
    light.dark_blue = blue;
}

void set_usual_light(void)
{
    set_light(16, 16, 16);
    set_dark(8, 8, 8);
    set_light_from(&ram_060461B4);
}

/* the points of a model alone */
#pragma inline(draw_points)
void draw_points(Model *m)
{
    see_points(m->points, m->count, seen);
}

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
    j->b = (long)a;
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
    j->b = (long)a;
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
    j->b = (long)a;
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

int share_06023638(Model *m, void * a)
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
    j->b = (long)a;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
}

int share_060236BE(Model *m, void *a, void *b)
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
    j->b = (long)a;
    j->c = (long)b;
    j->d = 0;
    CALL_SECOND = 0xffff;
    return 1;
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

void set_dark_colour(unsigned short c)
{
    light.dark_red = c & 31;
    light.dark_green = c >> 5 & 31;
    light.dark_blue = c >> 10 & 31;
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

/* does the face look away? */
int faces_away(Face *f, Seen *points)
{
    Point p;

    turn_direction(&f->normal, &p, top_matrix);
    if (dot_point(&p, points[f->corner].at) > 0) return 0;
    return 1;
}

int second_faces_away(Face *f, Seen *points)
{
    Point p;

    turn_direction(&f->normal, &p, second_matrix);
    if (dot_point(&p, points[f->corner].at) > 0) return 0;
    return 1;
}

/* the same, and the normal is wanted */
int turn_face(Face *f, Seen *points, Point *normal)
{
    turn_direction(&f->normal, normal, top_matrix);
    if (dot_point(normal, points[f->corner].at) > 0) return 0;
    return 1;
}

int second_turn_face(Face *f, Seen *points, Point *normal)
{
    turn_direction(&f->normal, normal, second_matrix);
    if (dot_point(normal, points[f->corner].at) > 0) return 0;
    return 1;
}

void sort_by_mean(long *z)
{
    long d = z[0] + z[1] + z[2] + z[3] >> 6;
    Entry *n;

    n = sorting.next;
    n->depth = d;
    n->a = sorting.kind;
    n->b = sorting.kind;
    sorting.next++;
    sorting.count++;
}

void second_sort_by_mean(long *z)
{
    long d = z[0] + z[1] + z[2] + z[3] >> 6;
    Entry *n;

    n = second_sorting.next;
    n->depth = d;
    n->a = second_sorting.kind;
    n->b = second_sorting.kind;
    second_sorting.next++;
    second_sorting.count++;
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
    n = sorting.next;
    n->depth = a >> 4;
    n->a = sorting.kind;
    n->b = sorting.kind;
    sorting.next++;
    sorting.count++;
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
    n = second_sorting.next;
    n->depth = a >> 4;
    n->a = second_sorting.kind;
    n->b = second_sorting.kind;
    second_sorting.next++;
    second_sorting.count++;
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
    n = sorting.next;
    n->depth = a >> 4;
    n->a = sorting.kind;
    n->b = sorting.kind;
    sorting.next++;
    sorting.count++;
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
    n = second_sorting.next;
    n->depth = a >> 4;
    n->a = second_sorting.kind;
    n->b = second_sorting.kind;
    second_sorting.next++;
    second_sorting.count++;
}

/* the same, but if it's to be the second one it is waited for */
void draw_or_wait(Model *m, int second)
{
    Job *j;

    if (second == 0) {
        draw_0602194E(m);
        return;
    }
    while (!TAKE_SECOND()) ;
    j = (Job *)((long)&job | UNCACHED);
    j->routine = second_06022DE2;
    j->a = (long)m;
    j->b = 0;
    j->c = 0;
    j->d = 0;
    CALL_SECOND = 0xffff;
}
