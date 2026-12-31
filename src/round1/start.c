/* 06090000: what the first episode begins with, its files, and the sea: a plane that is turned, with waves in it */
#include "task.h"
#include "drawing.h"
typedef struct {
    char unknown_00[14];
    short ramctl;          /* 0E */
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    short bgon;            /* 20 */
    short mzctl;           /* 22 */
    short sfsel;           /* 24 */
    char unknown_26[2];
    short chctla;          /* 28 */
    short chctlb;          /* 2A */
    short bmpna;           /* 2C */
    short bmpnb;           /* 2E */
    short pncn0;           /* 30 */
    short pncn1;           /* 32 */
    short pncn2;           /* 34 */
    short pncn3;           /* 36 */
    short pncr;            /* 38 */
    short plsz;            /* 3A */
    short map_high;             /* 3c: the high bits of the maps' addresses, 4 bits for each plane */
    short turning_map_high;     /* 3e: the same for the two turning planes */
    short maps_0ab, maps_0cd, maps_1ab, maps_1cd, maps_2ab, maps_2cd, maps_3ab, maps_3cd;       /* 40 */
    short turning_aab, turning_acd, turning_aef, turning_agh, turning_aij, turning_akl, turning_amn, turning_aop;       /* 50 */
    short turning_bab, turning_bcd, turning_bef, turning_bgh, turning_bij, turning_bkl, turning_bmn, turning_bop;       /* 60 */
    long x0, y0, zoom_x0, zoom_y0;                      /* 70 */
    long x1, y1, zoom_x1, zoom_y1;                      /* 80 */
    short x2, y2, x3, y3;                               /* 90 */
    short zmctl;           /* 98 */
    short scrctl;          /* 9A */
    char unknown_9c[12];
    long lines, back;      /* A8 */
    short rpmd;            /* B0 */
    short table_b2, table_b4;
    char unknown_b6[26];
    short wctla;           /* D0 */
    short wctlb;           /* D2 */
    short wctlc;           /* D4 */
    char unknown_d6[12];
    short sdctl;           /* E2 */
    short craofa;          /* E4 */
    short craofb;          /* E6 */
    short lnclen;          /* E8 */
    short sfprmd;          /* EA */
    short ccctl;           /* EC */
    short sfccmd;          /* EE */
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc;
    char unknown_fe[10];
    short ccrna;           /* 108 */
    short ccrnb;           /* 10A */
    short ccrr;            /* 10C */
    char unknown_10e[2];
    short clofen;          /* 110 */
    short clofsl;          /* 112 */
} Registers;
extern Registers *registers;
extern char which, changed;
typedef struct { long xx, xy, xz, yx, yy, yz, zx, zy, zz, x, y, z; } PlaneMatrix;
extern PlaneMatrix plane_matrix;
typedef struct { char which, turns_x, turns_z; } Turning;
extern Turning turning;
typedef struct {
    long unknown_00[13];
    short ex, ey, ez, unknown_3a;                       /* 34: the eye */
    short px, py, pz, unknown_42;                       /* 3C: what it turns about */
    long unknown_44[11];
} Rotation;       /* the table that the display turns a plane by */
extern Rotation ram_060829A4[4];
extern long *ram_06084B68[4];           /* how large each line is drawn */
typedef struct { long sines[4096]; } Sines;
typedef struct { short x, y, z; } Turn;
typedef struct {
    long x, y;
    char unknown_08[16];
    short turn[3];                      /* 18 */
} Place;
typedef struct {
    TaskRoutine routine;
    Task *next;
    void *memory;
    char unknown_0c, step, unknown_0e[2];
    Task *parent;
    Place place;                        /* 14 */
    long line;                          /* 34 */
    short wave, wave_speed;             /* 38 */
} Sea;
typedef struct { TaskRoutine shot; long unknown_04; TaskRoutine ray; } Weapons;
extern Weapons ram_0608681C;
extern Picture *pictures;
extern void *ram_06082398, *parts;
extern TaskRoutine ram_0607FD40;
extern short dragon_only;
extern long extra_weapons_xyz, extra_weapons_abc;
extern TaskRoutine ram_0603EF7C[], ram_06046B30[], ram_060B347C[];
extern char ram_060BFADC[], ram_060A7FB8[], ram_060A7FC4[], ram_060A8FC4[], ram_060AE004[];
extern short ram_060AF01C[], ram_060AE01C[];
extern long ram_060B30A8[], ram_060B30E4[], ram_060B30F8[], ram_060B3028[], ram_060B3068[], ram_06082B64[];
extern short ram_060B30FC[];
extern void *ram_060B301C[];
extern Turn ram_0607FB58;
extern long ram_0607FB4C[3], ram_06049F2C[];
void step_060117D4(Task *t);
void DragonShot(Task *t);
void DragonShot2(Task *t);
void DragonShot3(Task *t);
void DragonRay(Task *t);
void DragonRay2(Task *t);
void DragonRay3(Task *t);
int pick_held_extra_xyz(void);
int pick_held_extra_abc(void);
int start_song(int n, int how);
void init_collisions(void);
void add_task_list(Task *parent, TaskRoutine *list);
void queue_file(char *name, void *to);
void copy_later(void *from, void *to, int n);
void set_06011412(short how, void *a, long b, char *from);
void set_display_4(long *options);
void set_turning_options(long *options);
void set_second_turning_options(long *options);
void unpack_0601DEB4(long from, void *to);
void unpack_small_pages(void **from, char *to);
void set_turning_maps(int number, long *maps);
void set_factors(int n, long *a, long *b, void *to, int count);
void init_rotations(int n, char *to);
void start_turning(int how);
void add_frame_copy(int n);
void update_rotation(void);
int copy_0602BC9C(short *from);
void turn_plane_z(short a);
void move_plane(long x, long y);
void set_plane_angles(short a, short b);
void scale_plane(long x, long y);
void turn_rotation(short a);
long fixed_mul(long a, long b);
void wave_06090508(Sea *t);
void turn_060905BC(long *at, short *angle);

void start_06090000(Task *t)
{
    TaskRoutine ray;

    pictures = (Picture *)0x2fd198;
    ram_06082398 = (void *)0x2da7ac;
    parts = ram_060BFADC;
    ram_0607FD40 = step_060117D4;
    if (!dragon_only) {
        TaskRoutine usual = DragonShot;

        if (extra_weapons_xyz) {
            switch (pick_held_extra_xyz()) {
            case 2:
                ram_0608681C.shot = DragonShot2;
                break;
            case 3:
                ram_0608681C.shot = DragonShot3;
                break;
            default:
            case 1:
                ram_0608681C.shot = usual;
                break;
            }
        } else {
            ram_0608681C.shot = usual;
        }
    } else {
        ram_0608681C.shot = 0;
    }
    ray = DragonRay2;
    if (extra_weapons_abc) {
        switch (pick_held_extra_abc()) {
        case 2:
            ram_0608681C.ray = DragonRay3;
            break;
        case 3:
            ram_0608681C.ray = DragonRay;
            break;
        default:
        case 1:
            ram_0608681C.ray = ray;
            break;
        }
    } else {
        ram_0608681C.ray = ray;
    }
    start_song(1, 3);
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06046B30);
    add_task_list(t, ram_060B347C);
}

void step_06090134(Task *t)
{
    queue_file(ram_060A7FB8, (void *)0x25c2e500);
    copy_later(ram_060A7FC4, (void *)0x25f00000, 768);
    copy_later(ram_060A8FC4, (void *)0x25c78000, 144);
    copy_later(ram_060A8FC4 + 512, (void *)0x25c78200, 176);
    copy_later(ram_060A8FC4 + 1024, (void *)0x25c78400, 48);
    copy_later(ram_060A8FC4 + 1216, (void *)0x25c784c0, 16);
    copy_later(ram_060A8FC4 + 3072, (void *)0x25c78c00, 224);
    copy_later(ram_060A8FC4 + 3584, (void *)0x25c78e00, 96);
    copy_later(ram_060A8FC4 + 7712, (void *)0x25c79e20, 48);
    t->routine = 0;
}

void step_060901F8(Task *t)
{
    set_06011412(5, ram_060AE004, 1, 0);
    t->routine = 0;
}

void step_06090220(Sea *t)
{
    volatile Turn *turn = &ram_0607FB58;
    Place *p = &t->place;
    long *f;
    short n;

    switch (t->step) {
    case 0:
        copy_later(ram_060AF01C, (void *)0x25c78000, 8192);
        copy_later(ram_060AE01C, (void *)0x25f00000, 2048);
        set_display_4(ram_060B30A8);
        set_turning_options(ram_060B30E4);
        set_second_turning_options(ram_060B30F8);
        unpack_0601DEB4(0x2df80c, (void *)0x25e40000);
        unpack_small_pages(ram_060B301C, (char *)0x25e60000);
        registers->ramctl = registers->ramctl & 0xff00 | 0xb4, changed = 1;
        registers->cycle_a0 = 0x3fff7fff, changed = 1;
        set_turning_maps(0, ram_060B3028);
        set_turning_maps(1, ram_060B3068);
        set_factors(6, (f = ram_06082B64), f + 512, (void *)0x25e20000, 128);
        init_rotations(5, (char *)0x25e24000);
        *(short *)0x25e25000 = 0x500;
        registers->lines = registers->lines & 0xfff80000 | 0x12800;
        *(short *)0x25e25002 = 0x5e92;
        registers->back = registers->back & 0xfff80000 | 0x12801;
        registers->ccctl = registers->ccctl & ~0x100 | (1 ? 0x100 : 0), changed = 1;
        registers->order_f0 = 0x404;
        registers->order_f2 = 0x404;
        registers->order_f4 = 0x404;
        registers->order_f6 = 0x404, changed = 1;
        registers->planes_f8 = 0;
        registers->planes_fa = 0x700;
        registers->planes_fc = 3, changed = 1;
        ram_06049F2C[0] = 1;
        t->wave = 0;
        t->wave_speed = 2;
        t->step++;
    case 1:
        if (turn->x == 0) n = -11;
        else n = turn->x;
        p->turn[0] = n;
        p->turn[1] = 0;
        p->turn[2] = turn->z;
        start_turning(0);
        turn_060905BC(ram_0607FB4C, p->turn);
        add_frame_copy(6);
        update_rotation();
        if (ram_06049F2C[0]) wave_06090508(t);
        t->line = copy_0602BC9C(ram_060B30FC);
        p->x = 0x660000 - (turn->y << 13);
        p->y = (227 - t->line) << 16;
        start_turning(1);
        turn_plane_z(-p->turn[2]);
        move_plane(p->x, p->y);
        update_rotation();
        break;
    }
}

/* the lines grow with a wave that runs through them */
void wave_06090508(Sea *t)
{
    long *f = ram_06084B68[turning.which * 2 + which];
    int n = 424;
    short wave = t->wave;

    while (n--) {
        if (*f > 0 && *f < 65536) {
            *f = fixed_mul(*f, (2621 * ((Sines *)0x200000)->sines[wave & 4095] >> 16) + 65536);
        }
        f++;
        wave += 113;
    }
    t->wave += t->wave_speed;
}

void turn_060905BC(long *at, short *angle)
{
    Rotation *r = &ram_060829A4[(short)(turning.which * 2 + which)];
    PlaneMatrix *m = &plane_matrix;
    struct { long x, y, z; } d;

    set_plane_angles(-1024 - angle[0], -angle[1]);
    scale_plane(0x40000, 0x40000);
    turn_rotation(-angle[2]);
    d.x = r->ex - r->px;
    d.y = r->ey - r->py;
    d.z = r->ez - r->pz;
    m->x = (at[0] << 8) - m->xx * d.x - m->xy * d.y - m->xz * d.z - (r->px << 16);
    m->y = (at[2] << 8) - m->yx * d.x - m->yy * d.y - m->yz * d.z - (r->py << 16);
    m->z = (at[1] << 8) - m->zx * d.x - m->zy * d.y - m->zz * d.z - (r->pz << 16);
}
