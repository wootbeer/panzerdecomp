/* the large flyer of the fifth episode */
typedef struct { Body *body; } HungPart;
typedef struct {
    TASK
    Task *parent;
    long *from;                         /* 14 */
    long at[3], speed[3], unknown_30[40];
    HungPart parts[19];                     /* D0: what can be hit */
    char unknown_11c[12];
    short turns[3], unknown_12e, turning, unknown_132[3], angle, angle_step, wait, unknown_13e, kind; /* 128 */
    short gun_turns[3], unknown_148;    /* 142 */
    short left_a, left_b, left_c;       /* 14A */
    short until, strength;              /* 150 */
    short *list;                        /* 154 */
    char part, unknown_159[3];          /* 158 */
    long gun_a[3], gun_b[3], gun_c[3];             /* 15C */
    char unknown_180[12];
    short flags_a, flags_b, flags_c, unknown_192;             /* 18C */
    void *shapes, *others;              /* 194 */
    char unknown_19c[4];
    short top_turn;                     /* 1A0 */
    char unknown_1a2[10];
    long size;                          /* 1AC */
    signed char hit[4];                 /* 1B0: how long a part shows that it was */
    char unknown_1b4[4];
    long shown, blink;                  /* 1B8 */
} Carrier;
