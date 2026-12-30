/* What can be hit, and by what. 06005100 */
#include "collide.h"

/* 06005098: ? the same is at 060050A8 */
void test_collisions_06005098(void)
{
    test_layers();
    do {
        clear_layers();
    } while (0);
}

/* 060050A8: once for each picture */
void test_collisions(void)
{
    test_layers();
    clear_layers();
}

/* which layers are tested against which */
void init_collisions(void)
{
    layer_pair_count = 0;
    add_layer_pair(0, 2);
    add_layer_pair(0, 4);
    add_layer_pair(1, 2);
    add_layer_pair(0, 5);
    add_layer_pair(1, 5);
    add_layer_pair(3, 5);
    add_layer_pair(0, 3);
    add_layer_pair(1, 3);
    add_layer_pair(3, 3);
    init_bodies();
    clear_layers();
}

void init_bodies(void)
{
    Body *p = &bodies[127];
    int n;

    free_bodies = p;
    n = 127;
    while (n--) {
        p->is_free = 1;
        p->next = p - 1;
        p--;
    }
    p->is_free = 1;
    p->next = p;
    p->parent = 0;
    p->child = 0;
}

void clear_layers(void)
{
    int i;
    int n;
    List *p;
    Body **q;

    i = 6;
    q = &bodies->child;
    while (i--) {
        p = &layers[(short)i].all;
        p->first = 0;
        p->last = 0;
        p++;
        n = 400;
        while (n--) {
            p->first = 0;
            p->last = 0;
            p++;
        }
    }
    node_count = 0;
    if (*q) {
        last_free_body->next = free_bodies;
        free_bodies = *q;
        last_free_body = 0;
        *q = 0;
    }
}

int add_child(Body *parent, Body *b)
{
    if (parent == bodies) parent = 0;
    if (b != bodies) {
        b->parent = parent;
        b->child = 0;
        if (!parent) {
            b->next = 0;
        } else {
            b->next = parent->child;
            parent->child = b;
        }
    }
}

Body *new_body(void)
{
    Body *b, *c;
    c = free_bodies;
    b = c;
    b->is_hit = 0;
    b->is_free = 0;
    free_bodies = c->next;
    return c;
}

void new_bodies(int n, Body **out)
{
    Body *p = free_bodies;
    Body *b;

    while (n--) {
        *out++ = p;
        b = p;
        b->is_hit = 0;
        b->is_free = 0;
        p = p->next;
    }
    free_bodies = p;
}

void free_body(Body *b)
{
    if (!body_is_free(b)) {
        b->is_free = 1;
        if (b != bodies) {
            if (!bodies[0].child)
                bodies[0].child = b;
            else
                last_free_body->next = b;
            last_free_body = b;
        }
    }
}

void free_bodies_of(int n, Body **p)
{
    while (n--) { free_body(*p); p++; }
}

void reset_body(Body *b)
{
    b->is_hit = 0;
    b->is_free = 0;
}

void add_layer_pair(char a, char b)
{
    Pair *p;
    p = &layer_pairs[layer_pair_count];
    p->a = a;
    p->b = b;
    if (++layer_pair_count >= 20) fatal(0, 0);
}

void test_layers(void)
{
    int n = layer_pair_count;
    Pair *pair;
    Node *p, *q;
    Body *a, *b;
    List (*cell)[20];
    short x, z;
    short x0, x1, z0, z1;

    while (n--) {
        pair = &layer_pairs[n];
        p = layers[pair->a].all.first;
        while (p) {
            cell = layers[pair->b].cell;
            if (p->x == 0) {
                x0 = p->x;
                x1 = p->x + 1;
            } else if (p->x == 19) {
                x0 = p->x - 1;
                x1 = p->x;
            } else {
                x0 = p->x - 1;
                x1 = p->x + 1;
            }
            if (p->z == 0) {
                z0 = p->z;
                z1 = p->z + 1;
            } else if (p->z == 19) {
                z0 = p->z - 1;
                z1 = p->z;
            } else {
                z0 = p->z - 1;
                z1 = p->z + 1;
            }
            for (x = x0; x <= x1; x++) {
                for (z = z0; z <= z1; z++) {
                    q = cell[x][z].first;
                    while (q) {
                        b = q->body;
                        a = p->body;
                        if (a != b) test_trees(a, b);
                        q = q->next_in_cell;
                    }
                }
            }
            p = p->next;
        }
    }
}

void test_bodies(Body *a, Body *b)
{
    if (a != b) test_trees(a, b);
}

void test_trees(Body *a, Body *b)
{
    Body *first = b;
    int n;

    while (a) {
        if (body_is_free(a) == 1) return;
        if (!parent_can_be_hit(a)) return;
        if (!can_be_hit(a)) {
            a = a->next;
            continue;
        }
        for (; b; b = b->next) {
            if (body_is_free(b) == 1) return;
            if (!parent_can_be_hit(b)) return;
            if (!can_be_hit(b)) continue;
            if (shapes_touch(a, b) == 1) {
                Body *c, *d;
                n = 2;
                if (a->child) c = a->child;
                else { c = a; n--; }
                if (b->child) d = b->child;
                else { d = b; n--; }
                if (n) test_trees(c, d);
                else set_hit(a, b);
            }
        }
        a = a->next;
        b = first;
    }
}

int body_is_free(Body *b)
{
    char shape = b->place.shape;

    if (shape < 0 || shape >= 5) {
        b->is_free = 1;
        return 1;
    }
    if (b->is_free == 1) return 1;
    return 0;
}

int shapes_touch(Body *a, Body *b)
{
    char s = a->place.shape, t = b->place.shape;

    if (s > t) return shape_tests[0][t + s * 4](b, a);
    return shape_tests[0][t + s * 4](a, b);
}

void set_hit(Body *a, Body *b)
{
    if (has_tests(a) == 1) copy_hit(b, a);
    if (has_tests(b) == 1) copy_hit(a, b);
    mark_hit(a);
    mark_hit(b);
}

void mark_hit(Body *b)
{
    while (b) {
        b->is_hit |= 1;
        b = b->parent;
    }
}

int parent_can_be_hit(Body *b)
{
    if (!b->parent) return 1;
    if (b->parent->tests & b->parent->is_hit) return 0;
    return 1;
}

int can_be_hit(Body *b)
{
    if (b->tests & b->is_hit) return 0;
    return 1;
}

int has_tests(Body *b)
{
    if (b->tests) return 1;
    return 0;
}

void copy_hit(Body *from, Body *to)
{
    Place *q = &from->place;
    Place *p = &to->hit;
    Body *top = from;

    while (top->parent) top = top->parent;
    p->group = top->place.group;
    p->shape = q->shape;
    p->c = q->c;
    p->d = q->d;
    p->at[0] = q->at[0];
    p->at[1] = q->at[1];
    p->at[2] = q->at[2];
}

void add_to_layer(Body *b, Vector at)
{
    Layer *l;
    Node *n;
    List *p;
    Node *q;

    if (b == bodies) return;
    if (node_count >= 256) return;
    l = &layers[b->place.group];
    n = &nodes[node_count];
    if (find_cell(at, n)) return;
    n->body = b;
    n->next = 0;
    n->next_in_cell = 0;
    p = &l->all;
    if (q = p->last) q->next = n;
    else p->first = n;
    p->last = n;
    p = l->cell[n->x];
    p += n->z;
    if (q = p->last) q->next_in_cell = n;
    else p->first = n;
    p->last = n;
    node_count++;
}

int find_cell(Vector at, Node *n)
{
    short x = (at[0] >> 14) + 10, z = (at[2] >> 14) + 10;

    if (x < 0 || x >= 20 || z < 0 || z >= 20) return 1;
    n->x = x;
    n->z = z;
    return 0;
}

void set_line(Body *b, Vector from, Vector to)
{
    long *p = b->size;

    b->place.shape = 0;
    p[0] = from[0];
    p[1] = from[1];
    p[2] = from[2];
    p[3] = to[0] - from[0];
    p[4] = to[1] - from[1];
    p[5] = to[2] - from[2];
}

void set_sphere(Body *b, Vector at, long radius)
{
    long *p = b->size;

    b->place.shape = 1;
    p[0] = at[0];
    p[1] = at[1];
    p[2] = at[2];
    p[3] = radius;
}

void set_box(Body *b, Vector from, Vector to, long width)
{
    long *p = b->size;

    b->place.shape = 2;
    p[0] = from[0];
    p[1] = from[1];
    p[2] = from[2];
    p[3] = to[0] - from[0];
    p[4] = to[1] - from[1];
    p[5] = to[2] - from[2];
    p[6] = width;
}

#pragma inline(dot, squared)
static long dot(long *a, long *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}
static long squared(long *v)
{
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

long dot3(long *a, long *b);
long dot2(long *a, long *b);

typedef struct { long at[3], radius; } Sphere;
typedef struct { Line line; long radius; } ThickLine;
typedef struct { long at[3], side[3], second[3], normal[3]; } Triangle;    /* 0, 0C, 18, 24 */
void find_in_triangle(long *at, Triangle *t, long *along, long *along_second);

#define POSITIVE(x) ((x) > 0 ? (x) : -(x))
#define FAR 0x7fffffff

#pragma inline(across_x, across_y, across_z, squared_length, divide)
static long across_x(long *a, long *b)
{
    return a[1] * b[2] - a[2] * b[1] >> 16;
}
static long across_y(long *a, long *b)
{
    return a[2] * b[0] - a[0] * b[2] >> 16;
}
static long across_z(long *a, long *b)
{
    return a[0] * b[1] - a[1] * b[0] >> 16;
}
static long squared_length(long *v)
{
    long x = v[0], y = v[1], z = v[2];

    return x * x + y * y + z * z;
}
static void divide(long *v, long by)
{
    *v = fixed_div(*v, by);
}

/* 06005858: by its three corners; and which way it faces */
void set_triangle(Body *b, Vector p0, Vector p1, Vector p2)
{
    long *p = b->size;
    long size;

    b->place.shape = 3;
    p[0] = p0[0];
    p[1] = p0[1];
    p[2] = p0[2];
    p[3] = p1[0] - p0[0];
    p[4] = p1[1] - p0[1];
    p[5] = p1[2] - p0[2];
    p[6] = p2[0] - p0[0];
    p[7] = p2[1] - p0[1];
    p[8] = p2[2] - p0[2];
    p[9] = across_x(&p[3], &p[6]);
    p[10] = across_y(&p[3], &p[6]);
    p[11] = across_z(&p[3], &p[6]);
    size = square_root(squared_length(&p[9]));
    divide(&p[9], size);
    divide(&p[10], size);
    divide(&p[11], size);
}

/* 06005980: a line and a sphere; both get the place where */
int line_and_sphere(Body *a, Body *b)
{
    Line *line = (Line *)a->size;
    Sphere *sphere = (Sphere *)b->size;
    long along;
    long radius;

    if (point_to_line(sphere->at, line, &along) <= (radius = sphere->radius, radius * radius)) {
        a->size[12] = b->size[12] = line->at[0] + fixed_mul(along, line->step[0]);
        a->size[13] = b->size[13] = line->at[1] + fixed_mul(along, line->step[1]);
        a->size[14] = b->size[14] = line->at[2] + fixed_mul(along, line->step[2]);
        return 1;
    }
    return 0;
}

/* 06005A20: a line and a thick one */
int line_and_thick_line(Body *a, Body *b)
{
    ThickLine *thick = (ThickLine *)b->size;
    Line *line = (Line *)a->size;
    long along, along_thick;
    long radius;

    if (line_to_line(line, &thick->line, &along, &along_thick) <= (radius = thick->radius, radius * radius)) {
        a->size[12] = b->size[12] = line->at[0] + fixed_mul(along, line->step[0]);
        a->size[13] = b->size[13] = line->at[1] + fixed_mul(along, line->step[1]);
        a->size[14] = b->size[14] = line->at[2] + fixed_mul(along, line->step[2]);
        return 1;
    }
    return 0;
}

/* 06005AC4: a line and a triangle; both get the place where */
int line_and_triangle(Body *a, Body *b)
{
    Line *line = (Line *)a->size;
    Triangle *triangle = (Triangle *)b->size;
    long across, along, along_second;
    long at[3], d[3];
    long n;

    across = triangle->normal[0] * line->step[0] + triangle->normal[1] * line->step[1] + triangle->normal[2] * line->step[2];
    d[0] = triangle->at[0] - line->at[0];
    d[1] = triangle->at[1] - line->at[1];
    d[2] = triangle->at[2] - line->at[2];
    n = triangle->normal[0] * d[0] + triangle->normal[1] * d[1] + triangle->normal[2] * d[2];
    along = fixed_div(n, across);
    if (along < 0) goto leave;
    if (along <= 0x10000) {
        at[0] = fixed_mul(along, line->step[0]) + line->at[0];
        at[1] = fixed_mul(along, line->step[1]) + line->at[1];
        at[2] = fixed_mul(along, line->step[2]) + line->at[2];
        find_in_triangle(at, triangle, &along, &along_second);
        if (along >= 0 && along <= 0x10000 && along_second >= 0 && along_second <= 0x10000) {
            a->size[12] = b->size[12] = triangle->at[0] + fixed_mul(along, triangle->side[0]) + fixed_mul(along_second, triangle->second[0]);
            a->size[13] = b->size[13] = triangle->at[1] + fixed_mul(along, triangle->side[1]) + fixed_mul(along_second, triangle->second[1]);
            a->size[14] = b->size[14] = triangle->at[2] + fixed_mul(along, triangle->side[2]) + fixed_mul(along_second, triangle->second[2]);
            return 1;
        }
    }
leave:
    return 0;
}

#pragma inline(square)
static long square(long x)
{
    long *p = &x;

    return fixed_mul(*p, *p);
}

/* 06005C64: two spheres; both get the middle */
int sphere_and_sphere(Body *a, Body *b)
{
    Sphere *p = (Sphere *)a->size;
    Sphere *q = (Sphere *)b->size;
    long d[3];
    long n, radius;
    long *at, *other;

    d[0] = p->at[0] - q->at[0];
    d[1] = p->at[1] - q->at[1];
    d[2] = p->at[2] - q->at[2];
    if (POSITIVE(d[1]) > 16384) return 0;
    n = dot3(d, d);
    radius = p->radius + q->radius;
    if (n <= square(radius)) {
        at = &a->size[12];
        other = &b->size[12];
        at[0] = other[0] = (p->at[0] + q->at[0]) / 2;
        at[1] = other[1] = (p->at[1] + q->at[1]) / 2;
        at[2] = other[2] = (p->at[2] + q->at[2]) / 2;
        return 1;
    }
    return 0;
}

/* 06005D1E: a sphere and a thick line */
int sphere_and_thick_line(Body *a, Body *b)
{
    Sphere *sphere = (Sphere *)a->size;
    ThickLine *thick = (ThickLine *)b->size;
    Line *line = &thick->line;
    long along;
    long radius;

    if (point_to_line(sphere->at, line, &along) <= (radius = sphere->radius + thick->radius, radius * radius)) {
        a->size[12] = b->size[12] = line->at[0] + fixed_mul(along, line->step[0]);
        a->size[13] = b->size[13] = line->at[1] + fixed_mul(along, line->step[1]);
        a->size[14] = b->size[14] = line->at[2] + fixed_mul(along, line->step[2]);
        return 1;
    }
    return 0;
}

#pragma inline(part)
static long part(long *a, long *b)
{
    return (a[0] * b[0] >> 8) + (a[1] * b[1] >> 8) + (a[2] * b[2] >> 8);
}

/* 06005DCC: a sphere and a triangle: the sphere may touch it inside, or only one of its edges; both get the place where */
int sphere_and_triangle(Body *a, Body *b)
{
    Sphere *sphere = (Sphere *)a->size;
    Triangle *triangle = (Triangle *)b->size;
    Line edge;
    long at[3], d[3];
    long along_second, along;
    long length, away, n, sum, difference;
    long radius;

    { long x, y, z; long *v = triangle->normal; length = (x = v[0], x * x) + (y = v[1], y * y) + (z = v[2], z * z) >> 8; }
    d[0] = triangle->at[0] - sphere->at[0];
    d[1] = triangle->at[1] - sphere->at[1];
    d[2] = triangle->at[2] - sphere->at[2];
    if (POSITIVE(d[1]) > 16384) return 0;
    { long *v = triangle->normal; long s; s = d[0] * v[0] >> 8; s += d[1] * v[1] >> 8; away = s + (d[2] * v[2] >> 8); }
    n = away * away;
    if (n < 0) return 0;
    radius = sphere->radius;
    if (n >= (radius * radius >> 8) * length) return 0;
    along = fixed_div(away, length);
    at[0] = fixed_mul(along, triangle->normal[0]) + sphere->at[0];
    at[1] = fixed_mul(along, triangle->normal[1]) + sphere->at[1];
    at[2] = fixed_mul(along, triangle->normal[2]) + sphere->at[2];
    find_in_triangle(at, triangle, &along, &along_second);
    if (along >= 0 && along <= 0x10000 && along_second >= 0 && along_second <= 0x10000) {
        a->size[12] = b->size[12] = triangle->at[0] + fixed_mul(along, triangle->side[0]) + fixed_mul(along_second, triangle->second[0]);
        a->size[13] = b->size[13] = triangle->at[1] + fixed_mul(along, triangle->side[1]) + fixed_mul(along_second, triangle->second[1]);
        a->size[14] = b->size[14] = triangle->at[2] + fixed_mul(along, triangle->side[2]) + fixed_mul(along_second, triangle->second[2]);
        return 1;
    }
    difference = along - along_second;
    sum = along + along_second - 1;
    edge.at[0] = triangle->at[0];
    edge.at[1] = triangle->at[1];
    edge.at[2] = triangle->at[2];
    if (sum < 0) {
        if (difference < 0) {
            edge.step[0] = triangle->second[0];
            edge.step[1] = triangle->second[1];
            edge.step[2] = triangle->second[2];
        } else {
            edge.step[0] = triangle->side[0];
            edge.step[1] = triangle->side[1];
            edge.step[2] = triangle->side[2];
        }
    } else if (difference < 0) {
        edge.at[0] += triangle->second[0];
        edge.at[1] += triangle->second[1];
        edge.at[2] += triangle->second[2];
        edge.step[0] = triangle->side[0];
        edge.step[1] = triangle->side[1];
        edge.step[2] = triangle->side[2];
    } else {
        edge.at[0] += triangle->side[0];
        edge.at[1] += triangle->side[1];
        edge.at[2] += triangle->side[2];
        edge.step[0] = triangle->second[0];
        edge.step[1] = triangle->second[1];
        edge.step[2] = triangle->second[2];
    }
    if (point_to_line(sphere->at, &edge, &along) <= (radius = sphere->radius, radius * radius)) {
        a->size[12] = b->size[12] = (&edge)->at[0] + fixed_mul(along, (&edge)->step[0]);
        a->size[13] = b->size[13] = (&edge)->at[1] + fixed_mul(along, (&edge)->step[1]);
        a->size[14] = b->size[14] = (&edge)->at[2] + fixed_mul(along, (&edge)->step[2]);
        return 1;
    }
    return 0;
}

/* these two never touch */
int never_touch_060060F2(void)
{
    return 0;
}

/* 060060F6: two thick lines */
int thick_line_and_thick_line(Body *a, Body *b)
{
    ThickLine *thick = (ThickLine *)a->size;
    ThickLine *other = (ThickLine *)b->size;
    Line *line = &thick->line;
    long along, along_other;
    long radius;

    if (line_to_line(line, &other->line, &along, &along_other) <= (radius = thick->radius + other->radius, radius * radius)) {
        a->size[12] = b->size[12] = line->at[0] + fixed_mul(along, line->step[0]);
        a->size[13] = b->size[13] = line->at[1] + fixed_mul(along, line->step[1]);
        a->size[14] = b->size[14] = line->at[2] + fixed_mul(along, line->step[2]);
        return 1;
    }
    return 0;
}

/* 060062F0: how near two lines come to each other, squared; and how far along each that is, 0 to 1.0.
   It takes the best place on each line in turn, finds the nearest on the other, and keeps the better pair. */
long line_to_line(Line *a, Line *b, long *along_a, long *along_b)
{
    long d[3];
    long second_a[1], first_a[1], second_b[1], first_b[1];
    long second[1], first[1];
    long v[2][3];
    long length_a, length_b, both, to_a, to_b, over, n;
    long dz, dy, dx, bz, by, bx, az, ay, ax;
    long *p;

    d[0] = b->at[0] - a->at[0];
    d[1] = b->at[1] - a->at[1];
    d[2] = b->at[2] - a->at[2];
    if (POSITIVE(d[1]) > 16384) return FAR;
    p = a->step;
    length_a = (ax = p[0], ax * ax) + (ay = p[1], ay * ay) + (az = p[2], az * az);
    p = b->step;
    length_b = (bx = p[0], bx * bx) + (by = p[1], by * by) + (bz = p[2], bz * bz);
    both = bx * ax + by * ay + bz * az;
    to_b = bx * (dx = d[0]) + by * (dy = d[1]) + bz * (dz = d[2]);
    to_a = dx * ax + dy * ay + dz * az;
    v[0][0] = length_b;
    v[0][1] = both;
    v[1][0] = to_a;
    v[1][1] = -to_b;
    n = dot2(v[0], v[1]);
    over = fixed_mul(length_a, length_b) - fixed_mul(both, both);
    start_fixed_div(n, over);
    v[0][0] = both;
    v[0][1] = length_a;
    n = dot2(v[0], v[1]);
    *along_a = end_div();
    start_fixed_div(n, over);
    *along_b = end_div();

    if (*along_a < 0) {
        first_a[0] = 0;
        start_fixed_div(-to_b, length_b);
    } else if (*along_a <= 0x10000) {
        first_a[0] = *along_a;             /* and the division is still the one for along_b */
    } else {
        first_a[0] = 0x10000;
        start_fixed_div(both - to_b, length_b);
    }
    first_b[0] = end_div();
    if (first_b[0] < 0) first_b[0] = 0;
    else if (first_b[0] > 0x10000) first_b[0] = 0x10000;
    v[0][0] = fixed_mul(first_b[0], b->step[0]) - fixed_mul(first_a[0], a->step[0]) + d[0] << 8;
    v[0][1] = fixed_mul(first_b[0], b->step[1]) - fixed_mul(first_a[0], a->step[1]) + d[1] << 8;
    v[0][2] = fixed_mul(first_b[0], b->step[2]) - fixed_mul(first_a[0], a->step[2]) + d[2] << 8;
    first[0] = dot3(v[0], v[0]);

    if (*along_b < 0) {
        second_b[0] = 0;
        start_fixed_div(to_a, length_a);
    } else if (*along_b <= 0x10000) {
        second_b[0] = *along_b;
    } else {
        second_b[0] = 0x10000;
        start_fixed_div(to_a + both, length_a);
    }
    second_a[0] = end_div();
    if (first_a[0] < 0) first_a[0] = 0;       /* second_a was meant */
    else if (second_a[0] > 0x10000) second_a[0] = 0x10000;
    v[0][0] = fixed_mul(second_b[0], b->step[0]) - fixed_mul(second_a[0], a->step[0]) + d[0] << 8;
    v[0][1] = fixed_mul(second_b[0], b->step[1]) - fixed_mul(second_a[0], a->step[1]) + d[1] << 8;
    v[0][2] = fixed_mul(second_b[0], b->step[2]) - fixed_mul(second_a[0], a->step[2]) + d[2] << 8;
    second[0] = dot3(v[0], v[0]);

    if (first[0] < second[0]) {
        *along_a = first_a[0];
        *along_b = first_b[0];
        n = first[0];
    } else {
        *along_a = second_a[0];
        *along_b = second_b[0];
        n = second[0];
    }
    if (n < 0) n = FAR;
    return n;
}

/* 06006694: how far along its two sides a place in the plane of a triangle is, seen along the axis that allows it */
void find_in_triangle(long *at, Triangle *t, long *along, long *along_second)
{
    long d[3];
    long by;
    long unused[4];
    long n;

    d[0] = at[0] - t->at[0];
    d[1] = at[1] - t->at[1];
    d[2] = at[2] - t->at[2];
    if (t->normal[0]) {
        n = t->second[2] * d[1] - t->second[1] * d[2];
        by = t->side[1] * t->second[2] - t->side[2] * t->second[1];
        start_fixed_div(n, by);
        n = -t->side[2] * d[1] + t->side[1] * d[2];
        *along = end_div();
        start_fixed_div(n, by);
        *along_second = end_div();
    } else if (t->normal[1]) {
        n = t->second[0] * d[2] - t->second[2] * d[0];
        by = t->side[2] * t->second[0] - t->side[0] * t->second[2];
        start_fixed_div(n, by);
        n = -t->side[0] * d[2] + t->side[2] * d[0];
        *along = end_div();
        start_fixed_div(n, by);
        *along_second = end_div();
    } else if (t->normal[2]) {
        n = t->second[1] * d[0] - t->second[0] * d[1];
        by = t->side[0] * t->second[1] - t->side[1] * t->second[0];
        start_fixed_div(n, by);
        n = -t->side[1] * d[0] + t->side[0] * d[1];
        *along = end_div();
        start_fixed_div(n, by);
        *along_second = end_div();
    }
}

/* 0600619E: how far a point is from a line, squared; and how far along the line the nearest point is, 0 to 1.0 */
long point_to_line(long *at, Line *line, long *along)
{
    long d[3];
    long n, across, length;

    d[0] = at[0] - line->at[0];
    d[1] = at[1] - line->at[1];
    d[2] = at[2] - line->at[2];
    if (POSITIVE(d[1]) > 16384) return FAR;
    across = d[0] * line->step[0] + d[1] * line->step[1] + d[2] * line->step[2];
    if (across < 0) {
        *along = 0;
        n = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    } else {
        long *v = line->step;

        length = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
        if (across > length) {
            d[0] -= line->step[0];
            d[1] -= line->step[1];
            d[2] -= line->step[2];
            *along = 0x10000;
            n = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
        } else {
            start_fixed_div(across, length);
            { long x = d[0], y = d[1], z = d[2]; n = x * x + y * y + z * z - fixed_mul(*along = end_div(), across); }
        }
    }
    if (n < 0) n = FAR;
    return n;
}

void count_free_bodies(void)
{
    Body *b;
    int n;

    free_body_count = 0;
    b = &bodies[127];
    n = 127;
    while (n--) {
        if (b->is_free == 0) free_body_count++;
        b--;
    }
}
