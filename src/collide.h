/* What can be hit: a tree of 128 bodies, in six layers of 20 x 20 cells. */
typedef long Vector[3];         /* x, y, z */

typedef struct {                /* a place, and what is there */
    Vector at;
    char c, d, group, shape;    /* group: which layer; shape 0-4 */
} Place;

typedef struct Body {
    Place place;                /* 00 */
    long size[12];              /* 10: by shape */
    long touched[3];            /* 40: where it was hit */
    Place hit;                  /* 4C: the one it was hit by */
    char is_hit;                /* 5C */
    struct Body *parent;        /* 60 */
    struct Body *next;          /* 64 */
    struct Body *child;         /* 68 */
    long f6C, f70, f74;
    char tests;                 /* 78: which bits of is_hit stop it */
    char is_free;               /* 79 */
    short f7A;
    long f7C;
} Body;
/* what a body does to what it meets; `from` is where that comes from, or 0 */
#define HARMS(t, how, power, from) { \
    Body *b = t; \
    b->place.c = how; \
    b->place.d = power; \
    if (from) { \
        b->place.at[0] = (from)[0]; \
        b->place.at[1] = (from)[1]; \
        b->place.at[2] = (from)[2]; \
    } else { \
        b->place.at[0] = 0; \
        b->place.at[1] = 0; \
        b->place.at[2] = 0; \
    } \
}

typedef struct Node {           /* a body in a layer */
    Body *body;
    struct Node *next;          /* in the layer */
    short x, z;                 /* its cell */
    struct Node *next_in_cell;
} Node;

typedef struct { Node *first, *last; } List;
typedef struct { List all; List cell[20][20]; } Layer;

extern Body bodies[128];        /* 0 is the root */
extern Body *free_bodies, *last_free_body;
extern short free_body_count;
extern Node nodes[256];
extern short node_count;
extern Layer layers[6];
typedef struct { char a, b; } Pair;
extern Pair layer_pairs[20];
extern char layer_pair_count;
extern long (*shape_tests[5][5])();

void init_bodies(void);
void clear_layers(void);
int add_child(Body *parent, Body *b);
Body *new_body(void);
void new_bodies(int n, Body **out);
void free_body(Body *b);
void free_bodies_of(int n, Body **p);
void reset_body(Body *b);
void add_layer_pair(char a, char b);
void test_layers(void);
void test_bodies(Body *a, Body *b);
void test_trees(Body *a, Body *b);
int body_is_free(Body *b);
int shapes_touch(Body *a, Body *b);
void set_hit(Body *a, Body *b);
void mark_hit(Body *b);
int parent_can_be_hit(Body *b);
int can_be_hit(Body *b);
int has_tests(Body *b);
void copy_hit(Body *from, Body *to);
void add_to_layer(Body *b, Vector at);
int find_cell(Vector at, Node *n);
void set_line(Body *b, Vector from, Vector to);
void set_sphere(Body *b, Vector at, long radius);
void fatal(int a, int b);
typedef struct { long at[3], step[3]; } Line;
long point_to_line(long *at, Line *line, long *along);
long line_to_line(Line *a, Line *b, long *along_a, long *along_b);
long fixed_mul(long a, long b);
void start_fixed_div(long a, long b);
long end_div(void);
