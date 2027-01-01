/* The planes behind everything, for what an episode begins with (start.c of each). */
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
    char unknown_d6[10];
    short spctl;           /* E0 */
    short sdctl;           /* E2 */
    short craofa;          /* E4 */
    short craofb;          /* E6 */
    short lnclen;          /* E8 */
    short sfprmd;          /* EA */
    short ccctl;           /* EC */
    short sfccmd;          /* EE */
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc;
    char unknown_fe[2];
    short ccrsa, ccrsb, ccrsc, ccrsd;                   /* 100 */
    short ccrna;           /* 108 */
    short ccrnb;           /* 10A */
    short ccrr;            /* 10C */
    char unknown_10e[2];
    short clofen;          /* 110 */
    short clofsl;          /* 112 */
    char unknown_114[12];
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
typedef struct { long first[512], second[512]; } Factors;    /* of the sea's lines */
typedef struct {
    long at[2];                         /* 00 */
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
extern TaskRoutine ram_0603EF7C[], ram_06046B30[];
extern short ram_0607FB58[];            /* how the dragon leans and turns */
extern long ram_0607FB4C[3], ram_06049F2C[], ram_06082B64[];
#define FACTORS ((Factors *)ram_06082B64)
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
#define MOVE_PLANE(place) { Place *from = place; move_plane(from->at[0], from->at[1]); }
void set_plane_angles(short a, short b);
void scale_plane(long x, long y);
void turn_rotation(short a);
long fixed_mul(long a, long b);
