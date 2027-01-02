/* 0609C96A: a shade by how far away something small is, and a thing of many parts drawn with it */
typedef long Matrix[12];
typedef struct Bone {
    long unknown_00, x, y, z;
    short turn[3];              /* 10 */
    long depth, width;          /* 18 */
    void *shape;
    struct Bone *child, *next;  /* 24 */
} Bone;
typedef struct { long *x, *y, *z; short *turn_x, *turn_y, *turn_z; } Move;
typedef struct { short at[3]; } Point;
typedef struct { short count; Point *at; } Part;
extern Matrix *top_matrix;
void push_matrix(void);
void pop_matrix(void);
void translate_top_x(long x);
void translate_top_y(long y);
void translate_top_z(long z);
void rotate_top_x(short angle);
void rotate_top_y(short angle);
void rotate_top_z(short angle);
void rotate_top_zyx(short *angle);
void turn_point_near(Point *from, long *to, Matrix *m);
int is_in_view(long width, long depth);
void share_06023408(void *shape, long shade);

long shade_0609C96A(long depth)
{
    if (depth < 0x3200) return 0xc210;
    else if (depth < 0x4b00) return 0xc631;
    else if (depth < 0x6400) return 0xca52;
    else if (depth < 0x7d00) return 0xce73;
    else if (depth < 0x9600) return 0xd294;
    else if (depth < 0xaf00) return 0xd6b5;
    else if (depth < 0xc800) return 0xdad6;
    else if (depth < 0xe100) return 0xdef7;
    else if (depth < 0xfa00) return 0xe318;
    else if (depth < 0x11300) return 0xe739;
    else return 0xeb5a;
}

/* each part, what hangs from it, and the next one beside it; a move says where they are, picture by picture, or the part itself does */
void draw_0609CA46(Bone *b, Move *move, int now, Part *parts, long **places)
{
    push_matrix();
    if (move) {
        if (move->x == 0) translate_top_x(b->x);
        else translate_top_x(move->x[now]);
        if (move->y == 0) translate_top_y(b->y);
        else translate_top_y(move->y[now]);
        if (move->z == 0) translate_top_z(b->z);
        else translate_top_z(move->z[now]);
        if (move->turn_z == 0) rotate_top_z(b->turn[2]);
        else rotate_top_z(move->turn_z[now]);
        if (move->turn_y == 0) rotate_top_y(b->turn[1]);
        else rotate_top_y(move->turn_y[now]);
        if (move->turn_x == 0) rotate_top_x(b->turn[0]);
        else rotate_top_x(move->turn_x[now]);
        move++;
    } else {
        translate_top_x(b->x);
        translate_top_y(b->y);
        translate_top_z(b->z);
        rotate_top_zyx(b->turn);
    }
    if (parts) {
        Point *from = parts->at;
        long *to = *places;
        Matrix *m = top_matrix;
        int n;

        for (n = parts->count - 1; n >= 0; n--) {
            turn_point_near(from, to, m);
            from++;
            to += 3;
        }
        parts++;
        places++;
    }
    if (is_in_view(b->width, b->depth)) share_06023408(b->shape, shade_0609C96A(*(long *)((char *)top_matrix + 44)));
    if (b->child) draw_0609CA46(b->child, move, now, parts, places);
    pop_matrix();
    if (b->next) draw_0609CA46(b->next, move, now, parts, places);
}
