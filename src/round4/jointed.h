/* the large one of three joints, with a side of five on each hand */
typedef struct { long at[3], speed[3]; short unknown_18[5], turn[3]; } Flying;      /* at its place */
typedef struct { long at[3], from_dragon[3], step[3]; } Loose;        /* a side of five, out of its place */
typedef struct Jointed Jointed;
struct Jointed {
    TASK
    Task *parent;
    long unknown_14, at[3];             /* 18 */
    long speed[3], unknown_30[8];        /* 24 */
    long away[3];                       /* 50: from the dragon */
    short angle[3], unknown_62;         /* 5C */
    unsigned long is_a : 1, is_b : 1, is_c : 1, is_d : 1, is_e : 1, unknown_64 : 6, is_f : 1, is_g : 1, lost_tail : 1, lost_side : 1, lost_other : 1,
        hit_a : 1, hit_b : 1, hit_c : 1, is_h : 1, is_gone : 1, is_closed : 1, is_i : 1, unknown_66 : 9;    /* 64 */
    short now, frame, unknown_6c, time;
    char unknown_70, act, unknown_72, step_after;
    long unknown_74;
    void (*after)(Jointed *t, short frame);      /* 78: what it does next, or how it's drawn now */
    long seen_at[3];
    long from[3];                       /* 88: from that place */
    short turned[4];                    /* 94 */
    long seen_tail[3], seen_side[3], seen_other[3];   /* 7C, 9C, A8, B4: to the eye */
    long seen_end[3];                   /* C0 */
    Loose side;                         /* CC */
    short can_be_shot[8];               /* F0 */
    Vector *seen;                       /* 100 */
    long *target, target_a[3], target_b[3], target_c[3];   /* 104 */
    long (*places)[3];                  /* 12C */
    char life_a[1], life_b, life_c, side_a, side_b, unknown_135; short way;  /* 130 */
    unsigned short colour;              /* 138 */
    Body *bodies[17];                   /* 13C */
};
