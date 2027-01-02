/* the large flyer of the fifth episode */
typedef struct { Body *body; } HungPart;
struct Turner;
typedef struct {
    TASK
    Task *parent;
    long *from;                         /* 14 */
    long at[3], speed[3], unknown_30[40];
    HungPart parts[19];                     /* D0: what can be hit */
    long ends_at[3];  
    short turns[3], unknown_12e, turning, unknown_132;       /* 128 */
    struct Turner *turner;              /* 134: turns the guns */
    short angle, angle_step, wait, picture, kind;      /* 138 */
    short gun_turns[3];                 /* 142 */
    char guns, unknown_149;             /* 148: which are left, a bit for each */
    short left_a, left_b, left_c;       /* 14A */
    short until, strength;              /* 150 */
    short *list;                        /* 154 */
    char part, unknown_159[3];          /* 158 */
    long gun_a[3], gun_b[3], gun_c[3];             /* 15C */
    char unknown_180[12];
    short flags_a, flags_b, flags_c, unknown_192;             /* 18C */
    void **shapes, **others;            /* 194 */
    short unknown_19c, top_turning, top_turn, unknown_1a2[3];   /* 19C */
    long growing, size;                 /* 1A8 */
    signed char hit_a, hit_b, hit_c, hit_d;       /* 1B0: how long a part shows that it was hit */
    short sway_x, sway_y;               /* 1B4: where in the tables */
    long shown, blink;                  /* 1B8 */
} Carrier;
