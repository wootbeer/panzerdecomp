/* The dragon's shots and its homing laser. The same file is in every program with a dragon in it (src/PROGRAM/weapon.c);
   where each has it is in decomp/symbols.txt.
   The names of the routines are the programmers' own (docs/NAMES.md). */
#include "collide.h"
#include "task.h"
#include "drawing.h"

typedef struct {
    long at[3], step[3];                /* 00 */
    long speed;                         /* 18 */
    short way[3];                       /* 1C: up and down, left and right, over */
    short turn[3];                      /* 22: how fast it turns */
    long push[3];                       /* 28 */
    long gain;                          /* 34: of speed */
} Flight;

typedef struct {                        /* the rider: who fires */
    char unknown_00[0x174];
    short lets_go;                      /* 174: 1: the lasers go */
} Rider;

typedef struct {
    TaskRoutine routine;
    char unknown_04[9];
    char step;                          /* 0D */
    char unknown_0e[2];
    Rider *parent;                      /* 10 */
    short number, count;                /* 14 */
    long target[3], seen_target[3];     /* 18: seen_target: as the eye sees it */
    long far, last_far;                 /* 30 */
    short way[2];                       /* 38: to the target */
    long unknown_3c;
    Flight flight;                      /* 40 */
    long line[2][3];                    /* 78: what is drawn, and what hits */
    long trail[11][3];                  /* 90: where it was */
    short time;                         /* 114 */
    short unknown_116;
    Body body;                          /* 118 */
    short age;                          /* 198 */
    short unknown_19a;
    long *unknown_19c;
    short *flags;                       /* 1A0: of the target: 1: it can be seen? */
    long *target_at;                    /* 1A4 */
} Shot;

typedef struct {                        /* where a shot meets the water */
    char task[20];
    long at[3];                         /* 14 */
} Splash;

typedef struct { short what; char side, volume; } Sound;
typedef struct { char unknown_00[7]; char kind; } Song;

extern Sound sounds[32];
extern short last_sound;
extern Song *song;
extern long *top_matrix;
extern long ram_0607FCE0[], ram_0607FBF0[];
extern long ram_0607FD10[], data_06046154[];
extern long ram_0607FB70[3], ram_0607FB7C[3], ram_0607FBA0[3], ram_0607FBB8;
extern short ram_0607FB9A, ram_0607FBAC[3], ram_0607FBB4, ram_0607FBB6;
typedef struct { long sine[0x400], cosine[0x1000]; } SineTable;     /* a turn is 1000h */
#define SINES ((SineTable *)0x200000)->sine
#define COSINES ((SineTable *)0x200000)->cosine

Task *add_task(void *parent, void *routine);
int see_point(long *at, short *to);
int sub_060315C0(long *line, long *width, short *to, long *depth);
int sub_06026AA8(short *at);
void draw_edge(short *at, long depth, int colour);
long square_root(long x);
long fixed_div(long a, long b);
void angles_of(long *v, short *to);
int abs(int x);
long fixed_mul_div(long a, long b, long c);
void copy_matrix(long *from, long *to);
void rotate_y(int angle, long *m);
void rotate_z(int angle, long *m);
void put_0602FEC0(void);
void step_splash(Task *t);
void set_box(Body *b, Vector from, Vector to, long size);
void transform_0601F224(long *from, long *to, long *m);
void transform_0601F2BC(long *from, long *to, long *m);

extern short shot_sounds[2], spread_ways[8][3];
extern long ray_places[8][3], ray_steps[8][3], ray_pushes[8][3];
extern long ray2_ways[8][3], ray3_starts[8][3], ray3_places[8][3];
extern short corner_ways[4][8];
extern long target_pictures[4];
extern short target_modes[4];
extern long trail_size[2], trail_pictures[8];
extern long trail2_size[2], trail2_pictures[8];
extern Shades trail2_shades[8];
extern long trail1_size[2], trail1_pictures[8];
extern Shades trail1_shades[8];
extern Shades shot2_shades[4], shot3_shades[4];
extern short laser_pictures[4];
extern long laser_size[2];
extern Shades laser_shades[4];
extern short laser2_pictures[4];
extern long laser2_size[2];
extern Shades laser2_shades[4];

void dragonShot2(Shot *t);
void shot_normal_disp(Shot *t);
void shot_normal_disp_2(Shot *t);
void shot_normal_disp_3(Shot *t);
void lockon_lock(Shot *t);
void lockon_lock_2(Shot *t);
void lockon_cancel(Shot *t);
void lockon_cancel_2(Shot *t);
void lockon_cancel_3(Shot *t);
void lockon_hit(Shot *t);
void lockon_mir(Shot *t);
void shot_lock_target(Shot *t);
void shot_lock0_disp(Shot *t);
void shot_lock0_disp_2(Shot *t);
void make_target_data(Shot *t);
void shot_lock_mark(Shot *t);
void shot_lock_disp(Shot *t, int n);
void shot_lock_disp_2(Shot *t, int n);
void shot_lock_disp_1(Shot *t, int n);

/* an angle of 4096, from -2048 */
#define SIGNED(a) (((a) & 0xfff) >= 0x800 ? ((a) & 0xfff) - 0x1000 : ((a) & 0xfff))

#define LESS(a, to, n) { \
    if (SIGNED((to) - ((a) - (n))) >= 0) (a) = (to); \
    else (a) -= (n); \
}

#define MORE(a, to, n) { \
    if (SIGNED((to) - ((a) + (n))) <= 0) (a) = (to); \
    else (a) += (n); \
}

#define TURN(a, to, n) { \
    if (SIGNED((to) - (a)) < 0) LESS(a, to, n) \
    else MORE(a, to, n) \
}

#define COPY(to, from) { \
    (to)[0] = (from)[0]; \
    (to)[1] = (from)[1]; \
    (to)[2] = (from)[2]; }

#define ADD(to, v) { \
    (to)[0] += (v)[0]; \
    (to)[1] += (v)[1]; \
    (to)[2] += (v)[2]; \
}

#define SUM(to, a, b) { \
    (to)[0] = (a)[0] + (b)[0]; \
    (to)[1] = (a)[1] + (b)[1]; \
    (to)[2] = (a)[2] + (b)[2]; \
}

#define SUBTRACT(to, v) { \
    (to)[0] -= (v)[0]; \
    (to)[1] -= (v)[1]; \
    (to)[2] -= (v)[2]; \
}

#define LENGTH(v) square_root(fixed_mul((v)[0], (v)[0]) + fixed_mul((v)[1], (v)[1]) + fixed_mul((v)[2], (v)[2]))

/* the step, by its angles and its speed */
#define STEP(f) { \
    long flat; \
    (f)->step[1] = fixed_mul((f)->speed, SINES[(f)->way[0] & 0xfff]); \
    flat = fixed_mul((f)->speed, COSINES[(f)->way[0] & 0xfff]); \
    (f)->step[0] = fixed_mul(flat, SINES[(f)->way[1] & 0xfff]); \
    (f)->step[2] = fixed_mul(flat, COSINES[(f)->way[1] & 0xfff]); \
}

/* a corner of the mark goes from the edge of the screen to its place */
#define PLACE(n, middle, edge) \
    ((short *)corners)[n] = (edge - (middle + corner_ways[t->number & 3][n])) * t->time / 256 + (middle + corner_ways[t->number & 3][n]);

/* what it hits with: how hard, and which way it goes */
#define HIT(t, v, kind, power, stops) { \
    Place *p = &(t)->body.place; \
    p->c = kind; \
    p->d = power; \
    if (v) { \
        p->at[0] = (v)[0]; \
        p->at[1] = (v)[1]; \
        p->at[2] = (v)[2]; \
    } else { \
        p->at[0] = 0; \
        p->at[1] = 0; \
        p->at[2] = 0; \
    } \
    (t)->body.is_hit = 0; \
    (t)->body.tests = stops; \
}

#define APPROACH(a, to, n) { \
    if ((a) > (to)) { \
        if ((a) - (to) < (n)) (a) = (to); \
        else (a) -= (n); \
    } else { \
        if ((to) - (a) < (n)) (a) = (to); \
        else (a) += (n); \
    } \
}

#define PLAY(n) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = 127; \
    sounds[last_sound].what = -1; \
}

#define SET_PICTURE(c, p) { \
    Picture *from = (p); \
    (c)->address = from->address; \
    (c)->size = from->size; \
}

#define SET_CORNERS(c, at) { \
    short *p = &(at)[0]; \
    (c)->xa = p[0]; \
    (c)->ya = -p[1]; \
    (c)->xb = p[2]; \
    (c)->yb = -p[3]; \
    (c)->xc = p[4]; \
    (c)->yc = -p[5]; \
    (c)->xd = p[6]; \
    (c)->yd = -p[7]; }

/* the same, not in a loop */
#define SET_ITS_CORNERS(c, at) { \
    short *p; \
    (c)->xa = *(p = (at)); \
    (c)->ya = -p[1]; \
    (c)->xb = p[2]; \
    (c)->yb = -p[3]; \
    (c)->xc = p[4]; \
    (c)->yc = -p[5]; \
    (c)->xd = p[6]; \
    (c)->yd = -p[7]; }

#define END_COMMAND(d, c) \
    (d)->last = ((long)(c) - COMMANDS) >> 3; \
    (d)->commands++;

/* the last command, sorted by its depth */
#define ADD_ENTRY(d, far) { \
    Drawn *to = d; \
    Entry *n = to->next; \
    n->depth = (far) >> 4; \
    n->first = to->last; \
    n->last = to->last; \
    to->next++; \
    to->count++; }

void DragonShot(Shot *t)
{
    long unused[3];
    Flight *f = &t->flight;

    t->count++;
    switch (t->step) {
    case 0:
        ram_0607FBB8++;
        t->count = 0;
        put_0602FEC0();
        COPY(f->at, ram_0607FBA0)
        f->way[0] = ram_0607FBAC[0];
        f->way[1] = ram_0607FBAC[1];
        f->way[2] = ram_0607FBAC[2];
        f->speed = 0xa00;
        f->gain = 0x180;
        t->age = 0;
        t->unknown_116 = 0;
        t->body.place.group = 1;
        add_child(0, &t->body);
        t->step++;
    case 1: {
        long seen[2][3];

        if (t->body.is_hit != 0) {
            ram_0607FBB8--;
            t->routine = 0;
            return;
        }
        COPY(t->line[0], f->at)
        f->speed += f->gain;
        STEP(f)
        ADD(f->at, f->step)
        COPY(t->line[1], f->at)
        if (f->at[1] < 0) {
            Splash *s = (Splash *)add_task(t, step_splash);

            s->at[0] = f->at[0];
            s->at[1] = 0;
            s->at[2] = f->at[2];
            ram_0607FBB8--;
            t->routine = 0;
            if (shot_sounds[song->kind] > -1) PLAY(shot_sounds[song->kind])
            return;
        }
        shot_normal_disp(t);
        ADD(f->at, ram_0607FB7C)
        transform_0601F2BC(t->line[0], seen[0], top_matrix);
        transform_0601F2BC(t->line[1], seen[1], top_matrix);
        add_to_layer(&t->body, seen[1]);
        HIT(t, f->step, 0, 10, 1)
        set_box(&t->body, seen[1], seen[0], t->age * 128);
    }
    }
    if (++t->age > 14) {
        ram_0607FBB8--;
        t->routine = 0;
    }
}

/* one of nine */
void DragonShot2(Shot *t)
{
    Shot *n = (Shot *)add_task(t->parent, dragonShot2);

    n->number = t->count;
    if (++t->count > 8) t->routine = 0;
}

void dragonShot2(Shot *t)
{
    long unused[3];
    Flight *f = &t->flight;

    t->count++;
    switch (t->step) {
    case 0:
        ram_0607FBB8++;
        put_0602FEC0();
        COPY(f->at, ram_0607FBA0)
        f->way[0] = ram_0607FBAC[0] + spread_ways[t->number][0];
        f->way[1] = ram_0607FBAC[1] + spread_ways[t->number][1];
        f->speed = 0xa00;
        f->gain = 0x180;
        t->age = 0;
        t->unknown_116 = 0;
        t->body.place.group = 1;
        add_child(0, &t->body);
        t->step++;
    case 1: {
        long seen[2][3];

        if (t->body.is_hit != 0) {
            ram_0607FBB8--;
            t->routine = 0;
            return;
        }
        COPY(t->line[0], f->at)
        f->speed += f->gain;
        STEP(f)
        ADD(f->at, f->step)
        COPY(t->line[1], f->at)
        if (f->at[1] < 0) {
            Splash *s = (Splash *)add_task(t, step_splash);

            s->at[0] = f->at[0];
            s->at[1] = 0;
            s->at[2] = f->at[2];
            ram_0607FBB8--;
            t->routine = 0;
            if (shot_sounds[song->kind] > -1) PLAY(shot_sounds[song->kind])
            return;
        }
        shot_normal_disp_2(t);
        ADD(f->at, ram_0607FB7C)
        transform_0601F2BC(t->line[0], seen[0], top_matrix);
        transform_0601F2BC(t->line[1], seen[1], top_matrix);
        add_to_layer(&t->body, seen[1]);
        HIT(t, f->step, 0, 10, 1)
        set_box(&t->body, seen[1], seen[0], t->age * 128);
    }
    }
    if (++t->age > 14) {
        ram_0607FBB8--;
        t->routine = 0;
    }
}

/* nine of them, one after the other */
void DragonShot3(Shot *t)
{
    long unused[3];
    Flight *f = &t->flight;

    t->count++;
    switch (t->step) {
    case 0:
        ram_0607FBB8++;
        put_0602FEC0();
        COPY(f->at, ram_0607FBA0)
        f->way[0] = ram_0607FBAC[0];
        f->way[1] = ram_0607FBAC[1];
        f->speed = 0x1400;
        f->gain = 0x300;
        t->age = 0;
        t->unknown_116 = 0;
        t->body.place.group = 1;
        add_child(0, &t->body);
        t->step++;
    case 1: {
        long seen[2][3];

        COPY(t->line[0], f->at)
        f->speed += f->gain;
        STEP(f)
        ADD(f->at, f->step)
        COPY(t->line[1], f->at)
        if (f->at[1] < 0) {
            Splash *s = (Splash *)add_task(t, step_splash);

            s->at[0] = f->at[0];
            s->at[1] = 0;
            s->at[2] = f->at[2];
            ram_0607FBB8--;
            t->routine = 0;
            if (shot_sounds[song->kind] > -1) PLAY(shot_sounds[song->kind])
            return;
        }
        shot_normal_disp_3(t);
        ADD(f->at, ram_0607FB7C)
        transform_0601F2BC(t->line[0], seen[0], top_matrix);
        transform_0601F2BC(t->line[1], seen[1], top_matrix);
        add_to_layer(&t->body, seen[1]);
        HIT(t, f->step, 0, 10, 0)
        set_box(&t->body, seen[1], seen[0], t->age * 256);
    }
    }
    if (++t->age > 7) {
        ram_0607FBB8--;
        t->routine = 0;
    }
}

void DragonRay(Shot *t)
{
    int i;
    Flight *f = &t->flight;
    long v[3];
    long unused;

    if (t->step != 9 && t->step != 8) {
        if (*t->unknown_19c == 0 || (*t->flags & 2 ? 1 : 0)) {
            if (t->step == 6) {
                f->speed = LENGTH(f->step);
                angles_of(f->step, f->way);
                t->age = 90;
                t->step = 8;
            } else {
                *t->flags &= 1;
                t->routine = 0;
                return;
            }
        } else make_target_data(t);
        t->count++;
    }
    switch (t->step) {
    case 0:
        *t->flags |= 4;
        t->body.place.group = 1;
        add_child(0, &t->body);
        f->at[0] = 0;
        f->at[1] = 0;
        f->at[2] = -256;
        COPY(f->step, ray_steps[t->number])
        COPY(f->push, ray_pushes[t->number])
        t->time = 256;
        t->step++;
    case 1:
        if (t->parent->lets_go == 1) {
            *t->flags |= 64;
            t->time = t->number * 2;
            PLAY(2)
            t->step++;
        } else {
            if ((t->time -= 64) >= 0) shot_lock_target(t);
            else {
                *t->flags |= 64;
                PLAY(2)
                t->step++;
            }
        }
        break;
    case 2:
        shot_lock_mark(t);
        if (t->parent->lets_go == 1) {
            *t->flags |= 8;
            t->step++;
        }
        break;
    case 3:
        shot_lock_mark(t);
        COPY(t->line[0], t->line[1])
        ADD(f->step, f->push)
        APPROACH(f->at[0], ray_places[t->number][0], abs(f->step[0]))
        APPROACH(f->at[1], ray_places[t->number][1], abs(f->step[1]))
        APPROACH(f->at[2], ray_places[t->number][2], abs(f->step[2]))
        if (f->at[0] == ray_places[t->number][0] && f->at[1] == ray_places[t->number][1]
            && f->at[2] == ray_places[t->number][2]) t->step++;
        COPY(t->line[1], f->at)
        shot_lock0_disp(t);
        break;
    case 4:
        PLAY(0)
        *t->flags |= 16;
        t->age = 0;
        t->time = 0;
        transform_0601F224(f->at, v, ram_0607FBF0);
        COPY(f->at, v)
        COPY(t->trail[0], f->at)
        f->speed = ram_0607FB9A + 0x280;
        t->step++;
    case 5:
        shot_lock_mark(t);
        if (t->time < 9) {
            f->way[0] = ram_0607FBAC[0];
            f->way[1] = ram_0607FBAC[1];
            STEP(f)
            ADD(f->at, f->step)
            transform_0601F224(ray_places[t->number], v, ram_0607FBF0);
            for (i = 8; i > t->time; i--) COPY(t->trail[i], v)
            shot_lock_disp_1(t, 8);
            t->time++;
            break;
        }
        t->time = 0;
        t->step++;
    case 6:
        if (t->body.is_hit != 0) {
            switch (t->body.hit.group) {
            case 2:
            case 5:
                if (t->body.hit.c == 8) {
                    *t->flags &= 1;
                    f->step[0] = -f->step[0];
                    f->step[1] = -f->step[1];
                    f->step[2] = -f->step[2];
                }
                *t->flags &= 1;
                t->step = 9;
                t->time = 0;
                goto hit;
            default:
                *t->flags &= 1;
                t->step = 9;
                t->time = 0;
                goto hit;
            }
        }
        COPY(t->line[0], f->at)
        {
        long unused;
        short turn[2];
        short n;
        long speed;

        turn[0] = abs(SIGNED(f->way[0] - t->way[0]));
        turn[1] = abs(SIGNED(f->way[1] - t->way[1]));
        if (t->far < 0xa00) {
            n = 0x800;
            speed = t->far + 0x500;
        } else if (t->far < 0x3200) {
            n = fixed_mul_div(0x155, t->time - 100, 100) + 0x2aa;
            speed = fixed_mul_div(t->far, t->time, 100) + 0x1900;
        } else {
            n = fixed_mul_div(0x71, t->time - 100, 100) + 0xe3;
            speed = fixed_mul_div(t->far, t->time, 100) + 0x1900;
        }
        TURN(f->way[0], t->way[0], n)
        TURN(f->way[1], t->way[1], n)
        APPROACH(f->speed, speed, 128)
        STEP(f)
        ADD(f->at, f->step)
        COPY(t->line[1], f->at)
        }
        {
        long seen[2][3];

        transform_0601F2BC(t->line[0], seen[0], top_matrix);
        transform_0601F2BC(t->line[1], seen[1], top_matrix);
        add_to_layer(&t->body, seen[1]);
        HIT(t, f->step, 6, 50, 0)
        set_line(&t->body, seen[0], seen[1]);
        t->time++;
        shot_lock_disp_1(t, 8);
        shot_lock_mark(t);
        if (++t->age >= 100) {
            t->routine = 0;
            if (t->flags) *t->flags &= 1;
        }
        }
        break;
    case 8:
        if (t->body.is_hit != 0) {
            *t->flags &= 1;
            t->step = 9;
        } else {
            lockon_cancel_3(t);
            break;
        }
    case 9:
    hit:
        lockon_hit(t);
        break;
    case 10:
        lockon_mir(t);
        break;
    }
}

void DragonRay2(Shot *t)
{
    Flight *f = &t->flight;

    if (t->step != 7 && t->step != 6) {
        if (*t->unknown_19c == 0 || (*t->flags & 2 ? 1 : 0)) {
            if (t->step == 5) {
                f->speed = LENGTH(f->step);
                angles_of(f->step, f->way);
                t->age = 90;
                t->step = 6;
            } else {
                *t->flags &= 1;
                t->routine = 0;
                return;
            }
        } else make_target_data(t);
        t->count++;
    }
    switch (t->step) {
    case 0:
        *t->flags |= 4;
        t->body.place.group = 1;
        add_child(0, &t->body);
        t->time = 256;
        t->step++;
    case 1:
        if (t->parent->lets_go == 1) {
            *t->flags &= 1;
            t->routine = 0;
        } else {
            if ((t->time -= 64) >= 0) shot_lock_target(t);
            else {
                *t->flags |= 64;
                PLAY(2)
                t->step++;
            }
        }
        break;
    case 2:
        shot_lock_mark(t);
        if (t->parent->lets_go == 1) {
            t->time = t->number;
            t->step++;
        }
        break;
    case 3:
        shot_lock_mark(t);
        if (--t->time < 0) {
            *t->flags |= 8;
            t->step++;
        }
        break;
    case 4: {
        long v[3];

        *t->flags |= 16;
        PLAY(0)
        t->age = 0;
        t->time = 0;
        transform_0601F224(t->line[0], f->at, ram_0607FD10);
        transform_0601F224(ray2_ways[t->number], v, ram_0607FBF0);
        SUBTRACT(v, ram_0607FB70)
        COPY(f->step, v)
        SUM(f->step, ram_0607FB7C, f->step)
        t->step++;
    }
    case 5:
        if (t->body.is_hit != 0) {
            switch (t->body.hit.group) {
            case 2:
            case 5:
                if (t->body.hit.c == 8) {
                    *t->flags &= 1;
                    f->step[0] = -f->step[0];
                    f->step[1] = -f->step[1];
                    f->step[2] = -f->step[2];
                }
                *t->flags &= 1;
                t->step = 7;
                t->time = 0;
                goto hit;
            default:
                *t->flags &= 1;
                t->step = 7;
                t->time = 0;
                goto hit;
            }
        }
        lockon_lock(t);
        break;
    case 6:
        if (t->body.is_hit != 0) {
            *t->flags &= 1;
            t->step = 7;
        } else {
            lockon_cancel(t);
            break;
        }
    case 7:
    hit:
        lockon_hit(t);
        break;
    case 8:
        lockon_mir(t);
        break;
    }
}

void DragonRay3(Shot *t)
{
    Flight *f = &t->flight;
    long v[3];

    if (t->step != 7 && t->step != 6) {
        if (*t->unknown_19c == 0 || (*t->flags & 2 ? 1 : 0)) {
            if (t->step == 5) {
                f->speed = LENGTH(f->step);
                angles_of(f->step, f->way);
                t->age = 90;
                t->step = 6;
            } else {
                *t->flags &= 1;
                t->routine = 0;
                return;
            }
        } else make_target_data(t);
        t->count++;
    }
    switch (t->step) {
    case 0:
        *t->flags |= 4;
        t->body.place.group = 1;
        add_child(0, &t->body);
        t->time = 256;
        t->step++;
    case 1:
        if (t->parent->lets_go == 1) {
            *t->flags |= 64;
            PLAY(2)
            t->step++;
        } else {
            if ((t->time -= 64) >= 0) shot_lock_target(t);
            else {
                *t->flags |= 64;
                PLAY(2)
                t->time = 0;
                t->line[0][0] = 0;
                t->line[0][1] = -94;
                t->line[0][2] = -538;
                t->step++;
            }
        }
        break;
    case 2:
        shot_lock_mark(t);
        if (t->parent->lets_go == 1) {
            t->unknown_116 = t->number;
            t->step++;
        } else {
            long at[3];
            long m[12];

            copy_matrix(data_06046154, m);
            rotate_z(ram_0607FBB6, m);
            transform_0601F224(ray3_places[t->number], at, m);
            {
                long (*p)[3] = t->line;

                COPY(p[1], p[0])
            }
            if ((t->time += 16) > 256) t->time = 256;
            t->line[0][0] = at[0] * t->time / 256;
            t->line[0][1] = at[1] - -94 * t->time / 256 + -94;
            t->line[0][2] = at[2] - -538 * t->time / 256 + -538;
            shot_lock0_disp_2(t);
        }
        break;
    case 3:
        shot_lock_mark(t);
        if (--t->unknown_116 < 0) {
            *t->flags |= 8;
            transform_0601F224(t->line[0], f->at, ram_0607FBF0);
            t->step++;
        } else shot_lock0_disp_2(t);
        break;
    case 4: {
        long m[12];
        long w[3];

        shot_lock_mark(t);
        *t->flags |= 16;
        PLAY(0)
        t->age = 0;
        t->time = 0;
        copy_matrix(data_06046154, m);
        rotate_y(ram_0607FBB4, m);
        transform_0601F224(ray3_starts[t->number], w, m);
        transform_0601F224(w, v, ram_0607FBF0);
        SUBTRACT(v, ram_0607FB70)
        COPY(f->step, v)
        SUM(f->step, ram_0607FB7C, f->step)
        t->step++;
    }
    case 5:
        if (t->body.is_hit != 0) {
            *t->flags &= 1;
            t->step = 7;
            t->time = 0;
            goto hit;
        }
        lockon_lock_2(t);
        break;
    case 6:
        if (t->body.is_hit != 0) {
            *t->flags &= 1;
            t->step = 7;
        } else {
            lockon_cancel_2(t);
            break;
        }
    case 7:
    hit:
        lockon_hit(t);
        break;
    }
}

void lockon_lock(Shot *t)
{
    Flight *f = &t->flight;
    int i;
    long seen[2][3];

    COPY(t->line[0], f->at)
    f->push[0] = (t->target[0] - f->at[0] - f->step[0]) * t->time / 100;
    f->push[1] = (t->target[1] - f->at[1] - f->step[1]) * t->time / 100;
    f->push[2] = (t->target[2] - f->at[2] - f->step[2]) * t->time / 100;
    if (t->time != 0) {
        if (t->time < 6) {
            for (i = 0; i < 9; i++)
                t->trail[i][0] = ram_0607FB7C[0] + t->trail[i][0],
                t->trail[i][1] = ram_0607FB7C[1] + t->trail[i][1],
                t->trail[i][2] = ram_0607FB7C[2] + t->trail[i][2];
        }
        ADD(f->step, f->push)
        if (f->step[0] > 0x1900) f->step[0] = 0x1900;
        if (f->step[0] < -0x1900) f->step[0] = -0x1900;
        if (f->step[1] > 0x1900) f->step[1] = 0x1900;
        if (f->step[1] < -0x1900) f->step[1] = -0x1900;
        if (f->step[2] > 0x1900) f->step[2] = 0x1900;
        if (f->step[2] < -0x1900) f->step[2] = -0x1900;
        ADD(f->at, f->step)
    }
    COPY(t->line[1], f->at)
    transform_0601F2BC(t->line[1], seen[1], top_matrix);
    add_to_layer(&t->body, seen[1]);
    HIT(t, f->step, 6, 50, 1)
    set_sphere(&t->body, seen[1], (t->age - 75 < 0 ? 0 : t->age - 75) * 256 + 128);
    shot_lock_disp(t, t->time < 8 ? t->time : 8);
    shot_lock_mark(t);
    if (++t->age >= 100) {
        t->routine = 0;
        if (t->flags) *t->flags &= 1;
    }
    t->time++;
}

void lockon_lock_2(Shot *t)
{
    Flight *f = &t->flight;
    int i, k;
    long far;
    long seen[2][3];

    COPY(t->line[0], f->at)
    if (t->time != 0) {
        for (k = 0; k < 3; k++) {
            f->push[0] = (t->target[0] - f->at[0] - f->step[0]) * t->time / 1600;
            f->push[1] = (t->target[1] - f->at[1] - f->step[1]) * t->time / 1600;
            f->push[2] = (t->target[2] - f->at[2] - f->step[2]) * t->time / 1600;
            ADD(f->step, f->push)
            far = LENGTH(f->step);
            if (far > 0x280) {
                far = fixed_div(0x280, far);
                f->step[0] = fixed_mul(far, f->step[0]);
                f->step[1] = fixed_mul(far, f->step[1]);
                f->step[2] = fixed_mul(far, f->step[2]);
            }
            ADD(f->at, f->step)
        }
        if (t->time < 6) {
            for (i = 0; i < 9; i++)
                t->trail[i][0] = ram_0607FB7C[0] + t->trail[i][0],
                t->trail[i][1] = ram_0607FB7C[1] + t->trail[i][1],
                t->trail[i][2] = ram_0607FB7C[2] + t->trail[i][2];
        }
    }
    COPY(t->line[1], f->at)
    transform_0601F2BC(t->line[1], seen[1], top_matrix);
    add_to_layer(&t->body, seen[1]);
    HIT(t, f->step, 6, 50, 1)
    set_sphere(&t->body, seen[1], (t->age - 75 < 0 ? 0 : t->age - 75) * 256 + 128);
    shot_lock_disp_2(t, t->time < 8 ? t->time : 8);
    shot_lock_mark(t);
    if (++t->age >= 100) {
        t->routine = 0;
        if (t->flags) *t->flags &= 1;
    }
    t->time++;
}

/* the target is gone: it slows down and flies on by itself, up or down */
void lockon_cancel(Shot *t)
{
    Flight *f = &t->flight;
    long seen[3];

    f->speed = (f->speed += -128) > 0 ? f->speed : 0;
    STEP(f)
    ADD(f->at, f->step)
    transform_0601F2BC(f->at, seen, top_matrix);
    add_to_layer(&t->body, seen);
    HIT(t, f->step, 6, 50, 0)
    set_sphere(&t->body, seen, t->age * 64 + 512);
    if (seen[0] > 0) TURN(f->turn[1], -204, 5)
    else TURN(f->turn[1], 102, 5)
    f->way[1] += f->turn[1];
    TURN(f->way[0], 0, 10)
    t->time++;
    shot_lock_disp(t, t->time < 8 ? t->time : 8);
    if (++t->age >= 100) t->routine = 0;
}

void lockon_cancel_2(Shot *t)
{
    Flight *f = &t->flight;
    long seen[3];

    f->speed = (f->speed += -64) > 128 ? f->speed : 128;
    STEP(f)
    ADD(f->at, f->step)
    transform_0601F2BC(f->at, seen, top_matrix);
    add_to_layer(&t->body, seen);
    HIT(t, f->step, 6, 50, 0)
    set_sphere(&t->body, seen, t->age * 64 + 512);
    if (seen[0] > 0) TURN(f->turn[1], -204, 5)
    else TURN(f->turn[1], 204, 5)
    TURN(f->turn[0], 204, 5)
    f->way[0] += f->turn[0];
    f->way[1] += f->turn[1];
    t->time++;
    shot_lock_disp_2(t, t->time < 8 ? t->time : 8);
    if (++t->age >= 100) t->routine = 0;
}

void lockon_cancel_3(Shot *t)
{
    Flight *f = &t->flight;
    long seen[3];

    f->speed = (f->speed += -32) > 128 ? f->speed : 128;
    STEP(f)
    ADD(f->at, f->step)
    transform_0601F2BC(f->at, seen, top_matrix);
    add_to_layer(&t->body, seen);
    HIT(t, f->step, 6, 50, 0)
    set_sphere(&t->body, seen, t->age * 64 + 512);
    if (seen[0] > 0) TURN(f->turn[1], -204, 5)
    else TURN(f->turn[1], 204, 5)
    TURN(f->turn[0], 204, 5)
    f->way[0] += f->turn[0];
    f->way[1] += f->turn[1];
    t->time++;
    shot_lock_disp_1(t, t->time < 8 ? t->time : 8);
    if (++t->age >= 100) t->routine = 0;
}

void lockon_hit(Shot *t)
{
    if (++t->time < 9) shot_lock_disp(t, 8);
    else t->routine = 0;
}

/* sent back */
void lockon_mir(Shot *t)
{
    Flight *f = &t->flight;

    ADD(f->at, f->step)
    shot_lock_disp(t, 8);
    if (++t->age >= 100) t->routine = 0;
}

/* the mark that closes in on the target; time: from 256 to 0 */
void shot_lock_target(Shot *t)
{
    short at[2];
    long corners[4];                    /* two shorts each */
    int n;

    if (see_point(t->seen_target, at)) {
        PLACE(0, at[0], -88)
        PLACE(1, at[1], 56)
        PLACE(2, at[0], -88)
        PLACE(3, at[1], -56)
        PLACE(4, at[0], 88)
        PLACE(5, at[1], -56)
        PLACE(6, at[0], 88)
        PLACE(7, at[1], 56)
        n = t->time * 24 / 256 + 8;
        draw_edge((short *)corners, t->seen_target[2], (unsigned short)(n << 10 | n << 5 | n | 0x8000));
    }
}

/* and once it is there */
void shot_lock_mark(Shot *t)
{
    short at[2];
    long unused[7];

    if (see_point(t->seen_target, at)) {
        Drawn *d;
        Command *c;

        at[0] -= 12;
        at[1] += 12;
        d = &drawn;
        c = d->command++;
        c->control = 0x1a00;
        c->mode = target_modes[t->count & 3];
        c->colour = 0xf17c;
        SET_PICTURE(c, &pictures[target_pictures[t->count & 3]])
        c->xa = at[0];
        c->ya = -at[1];
        END_COMMAND(d, c)
        ADD_ENTRY(d, 0)
    }
}

void shot_lock_disp(Shot *t, int n)
{
    int i;
    long depth;
    short at[8];

    for (i = 8; i > 0; i--) COPY(t->trail[i], t->trail[i - 1])
    COPY(t->trail[0], t->flight.at)
    if (t->line[0][1] < 0);
    n = n < 8 ? n : 8;
    for (i = n - 1; i >= 0; i--) {
        if (sub_060315C0(t->trail[i], trail_size, at, &depth) && sub_06026AA8(at)) {
            Drawn *d = &drawn;
            Command *c = d->command++;

            c->control = 0x1002;
            c->mode = 0x8b;
            c->colour = 0xf17c;
            SET_PICTURE(c, &pictures[trail_pictures[i]])
            SET_CORNERS(c, at)
            END_COMMAND(d, c)
            ADD_ENTRY(d, depth)
        }
    }
}

void shot_lock_disp_2(Shot *t, int n)
{
    int i, many;
    long depth;
    short at[8];

    for (i = 8; i > 0; i--) COPY(t->trail[i], t->trail[i - 1])
    COPY(t->trail[0], t->flight.at)
    if (t->line[0][1] < 0);
    if (n < 8) many = n;
    else many = 8;
    for (i = 0; i < many; i++) {
        if (sub_060315C0(t->trail[i], trail2_size, at, &depth) && sub_06026AA8(at)) {
            Drawn *d = &drawn;
            Command *c;
            Shades *s = --d->shades;

            *s = trail2_shades[i];
            c = d->command++;
            c->control = 0x1002;
            c->mode = 0x8f;
            c->colour = 0xf17c;
            SET_PICTURE(c, &pictures[trail2_pictures[i]])
            c->shading = (long)s >> 3;
            SET_CORNERS(c, at)
            END_COMMAND(d, c)
            ADD_ENTRY(d, depth)
        }
    }
}

void shot_lock_disp_1(Shot *t, int n)
{
    int i, many;
    long depth;
    short at[8];

    for (i = 8; i > 0; i--) COPY(t->trail[i], t->trail[i - 1])
    COPY(t->trail[0], t->flight.at)
    if (t->line[0][1] < 0);
    if (n < 8) many = n;
    else many = 8;
    for (i = 0; i < many; i++) {
        if (sub_060315C0(t->trail[i], trail1_size, at, &depth) && sub_06026AA8(at)) {
            Drawn *d = &drawn;
            Command *c;
            Shades *s = --d->shades;

            *s = trail1_shades[i];
            c = d->command++;
            c->control = 0x1002;
            c->mode = 0x8f;
            c->colour = 0xf17c;
            SET_PICTURE(c, &pictures[trail1_pictures[i]])
            c->shading = (long)s >> 3;
            SET_CORNERS(c, at)
            END_COMMAND(d, c)
            ADD_ENTRY(d, depth)
        }
    }
}

void shot_normal_disp(Shot *t)
{
    long width[2];
    short at[8];
    long depth;

    if (t->age & 1) width[0] = width[1] = 0x300;
    else width[0] = width[1] = 0x100;
    if (sub_060315C0(t->line[0], width, at, &depth) && sub_06026AA8(at)) {
        Drawn *d = &drawn;
        Command *c = d->command++;

        c->control = 0x1002;
        c->mode = 0x88;
        c->colour = 0xf130;
        SET_PICTURE(c, &pictures[377])
        SET_ITS_CORNERS(c, at)
        END_COMMAND(d, c)
        ADD_ENTRY(d, depth)
    }
}

void shot_normal_disp_2(Shot *t)
{
    long width[2];
    short at[8];
    long depth;

    if (t->age & 1) width[0] = width[1] = 0x300;
    else width[0] = width[1] = 0x100;
    if (sub_060315C0(t->line[0], width, at, &depth) && sub_06026AA8(at)) {
        Drawn *d = &drawn;
        Command *c;
        Shades *s = --d->shades;

        *s = shot2_shades[t->count + ram_0607FBB8 & 3];
        c = d->command++;
        c->control = 0x1002;
        c->mode = 0x8f;
        c->colour = 0xf130;
        SET_PICTURE(c, &pictures[377])
        c->shading = (long)s >> 3;
        SET_ITS_CORNERS(c, at)
        END_COMMAND(d, c)
        ADD_ENTRY(d, depth)
    }
}

void shot_normal_disp_3(Shot *t)
{
    long width[2];
    short at[8];
    long depth;

    if (t->age & 1) width[0] = width[1] = 0xa00;
    else width[0] = width[1] = 0x100;
    if (sub_060315C0(t->line[0], width, at, &depth) && sub_06026AA8(at)) {
        Drawn *d = &drawn;
        Command *c;
        Shades *s = --d->shades;

        *s = shot3_shades[t->count + ram_0607FBB8 & 3];
        c = d->command++;
        c->control = 0x1002;
        c->mode = 0x8f;
        c->colour = 0xf130;
        SET_PICTURE(c, &pictures[377])
        c->shading = (long)s >> 3;
        SET_ITS_CORNERS(c, at)
        END_COMMAND(d, c)
        ADD_ENTRY(d, depth)
    }
}

void shot_lock0_disp(Shot *t)
{
    short at[8];
    long line[2][3];
    long depth;

    transform_0601F224(t->line[0], line[0], ram_0607FBF0);
    transform_0601F224(t->line[1], line[1], ram_0607FBF0);
    if (sub_060315C0((long *)line, laser_size, at, &depth) && sub_06026AA8(at)) {
        Drawn *d = &drawn;
        Command *c;
        Shades *s = --d->shades;

        *s = laser_shades[t->count & 3];
        c = d->command++;
        c->control = 0x1002;
        c->mode = 0x8f;
        c->colour = 0xf17c;
        SET_PICTURE(c, &pictures[laser_pictures[t->count & 3]])
        c->shading = (long)s >> 3;
        SET_ITS_CORNERS(c, at)
        END_COMMAND(d, c)
        ADD_ENTRY(d, depth)
    }
}

void shot_lock0_disp_2(Shot *t)
{
    short at[8];
    long line[2][3];
    long depth;

    transform_0601F224(t->line[0], line[0], ram_0607FBF0);
    transform_0601F224(t->line[1], line[1], ram_0607FBF0);
    if (sub_060315C0((long *)line, laser2_size, at, &depth) && sub_06026AA8(at)) {
        Drawn *d = &drawn;
        Command *c;
        Shades *s = --d->shades;

        *s = laser2_shades[t->count & 3];
        c = d->command++;
        c->control = 0x1002;
        c->mode = 0x8f;
        c->colour = 0xf17c;
        SET_PICTURE(c, &pictures[laser2_pictures[t->count & 3]])
        c->shading = (long)s >> 3;
        SET_ITS_CORNERS(c, at)
        END_COMMAND(d, c)
        ADD_ENTRY(d, depth)
    }
}

/* where the target is, how far and which way */
void make_target_data(Shot *t)
{
    long moved[3];
    long to[3];
    short way[3];

    COPY(moved, t->target)
    if (*t->flags & 1 ? 1 : 0) {
        COPY(t->seen_target, t->target_at)
        transform_0601F224(t->seen_target, t->target, ram_0607FCE0);
    } else {
        COPY(t->target, t->target_at)
        transform_0601F2BC(t->target, t->seen_target, top_matrix);
    }
    moved[0] = t->target[0] - moved[0];
    moved[1] = t->target[1] - moved[1];
    moved[2] = t->target[2] - moved[2];
    t->last_far = LENGTH(moved);
    to[0] = t->target[0] - t->flight.at[0];
    to[1] = t->target[1] - t->flight.at[1];
    to[2] = t->target[2] - t->flight.at[2];
    t->far = LENGTH(to);
    angles_of(to, way);
    t->way[0] = way[0];
    t->way[1] = way[1];
}
