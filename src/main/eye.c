/* 0600FE3C: the eye that goes with the dragon. */

typedef long Matrix[12];
typedef struct {
    long unknown_00[2];
    long (*from)[3];                    /* 08 */
    long (*at)[3];                      /* 0C */
    short *lean;                        /* 10 */
    long *unknown_14;
} Eyes;
typedef struct { char unknown_00[136]; short lean; char unknown_8a[182]; char unknown_140[24]; long at[3]; short unknown_164[3], turn[3]; } Eye;
extern long ram_0607FBF0[];
int angles_from(long *v, short *angles);
void copy_matrix(long *from, long *to);
void translate(long *v, long *m);
void rotate_x(short a, long *m);
void rotate_y(short a, long *m);
void rotate_z(short a, long *m);
void find_turn(short *to, long *m);

/* 0600FE3C: where the eye is beside the dragon, and which way it looks */
void place_eye_0600FE3C(char *to, Eyes *e, int n, void *t)
{
    long d[3];
    short a[3];
    long m[12];
    struct { char unknown_00[24]; long at[3]; short unknown_24[3], turn[3]; } *w = (void *)((char *)t + 320);
    long *q;

    if (e->unknown_14) ;
    if (e->at) {
        d[0] = e->at[n][0];
        d[1] = e->at[n][1];
        d[2] = e->at[n][2];
    } else {
        d[0] = d[1] = d[2] = 0;
    }
    d[0] -= e->from[n][0];
    d[1] -= e->from[n][1];
    d[2] -= e->from[n][2];
    angles_from(d, a);
    if (e->lean) a[2] = e->lean[n];
    else a[2] = 0;
    copy_matrix(ram_0607FBF0, m);
    rotate_z(-((Eye *)t)->lean, m);
    translate(e->from[n], m);
    rotate_y(a[1], m);
    rotate_x(a[0], m);
    rotate_z(a[2], m);
    q = m;
    w->at[0] = q[9];
    w->at[1] = q[10];
    w->at[2] = q[11];
    find_turn(w->turn, m);
}
