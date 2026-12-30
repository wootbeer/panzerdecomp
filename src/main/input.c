/* 06025DA8, 0602636A: the controllers: what the buttons mean, repeats, taps and long presses. */

typedef struct {
    char x, y, z;                       /* 00 */
    long held, pressed, let_go;         /* 04, a bit for each button */
    long repeated, repeated_fast, tapped;       /* 10 */
    long held_on, tapped_twice;         /* 1C */
    long long_press, long_let_go;       /* 24: of the fire button */
    long both_pressed;                  /* 2C */
} Pad;

typedef struct {
    char c0, c1, c2, c3, c4, c5, c6, c7, c8;
    long buttons_12, buttons_16;        /* 0C */
    long unknown_14, unknown_18, unknown_1c;
    long unknown_20;
    long time;                          /* 24: the fire button's */
    long both_time;                     /* 28: since one of the two was pressed, or minus that */
    long repeats[32], fast_repeats[32], taps[32], holds[32];            /* 2C */
    long buttons[16];                   /* 22C: which does what */
    long kept_buttons[16];              /* 26C */
    Pad pads[16];                       /* 2AC: the last ones */
} Input;

#define COMMAND (*(volatile unsigned char *)0x2010001f)
#define BUSY (*(volatile unsigned char *)0x20100063)
#define TO_SMPC ((ToSmpc *)0x20100000)
#define FROM_SMPC ((FromSmpc *)0x20100020)

typedef struct {
    unsigned char gap_0, status, gap_2, pads, gap_4, end;
} ToSmpc;

typedef struct {
    unsigned char unknown_00[25], memory_0, gap_1, memory_1, gap_2, memory_2, gap_3, memory_3;
} FromSmpc;

typedef struct { unsigned char unknown_00[9], b9, gap_10, b11, gap_12, b13, gap_14, b15; } Smpc70;
#define SMPC_70 ((Smpc70 *)0x20100070)

typedef struct {
    char unknown_00[32];
    long line, kind, unknown_28, sound, unknown_30, unknown_34, unknown_38;     /* 20 */
    long buttons[8];                    /* 3C */
} Settings;

typedef struct { long stopped, once, step, unknown_0c, unknown_10, again; } Hidden;
typedef struct { long count, held[128]; } History;
extern Hidden ram_0608239C;
int read_060261E0(long *held, char *stick);
void read_060265D8(long held, char *stick);
void repeat_buttons(Input *in, Pad *p);
void repeat_buttons_fast(Input *in, Pad *p);
void tap_buttons(Input *in, Pad *p);
void hold_buttons(Input *in, Pad *p);
void press_long(Input *in, Pad *p);
void press_both(Input *in, Pad *p);
extern Input input;
extern long ram_06082358[15], ram_060823B8;
extern char ram_06081D1E;
typedef struct { unsigned char value, unknown_01; } Reply;      /* the SMPC's, one byte in two */
typedef struct {
    unsigned short held, buttons[10];
    short x, y, z;
    long kind;
} Recorded;                             /* a demo's */
typedef struct {
    long held, pressed, let_go;
    long repeated, repeated_fast, tapped;
    long held_on, tapped_twice;
    long long_press, long_let_go;
    long both_pressed;
    long x, y, z;
    long kind;
} Control;                              /* what the game reads */
extern long ram_06084BD4;
extern long ram_06046274[16];           /* how fast the stick follows the buttons */
extern Recorded *ram_06082394;
struct Fire { long unknown_00[11], first, unknown_30[3], second; };      /* the buttons that fire */
extern struct Fire ram_06081FD8;
extern long ram_00237EF0[], ram_00237F00[], ram_00237F0C[], ram_00237F2C[];
extern unsigned char smpc_memory[4];

void ask_smpc_memory(void);
void usual_buttons(void);
void keep_buttons(void);

void init_input(void)
{
    input.unknown_20 = 1;
    usual_buttons();
    keep_buttons();
    ask_smpc_memory();
}

void ask_smpc_memory(void)
{
    unsigned char *to = smpc_memory;

    while (BUSY & 1) ;
    BUSY = 1;
    TO_SMPC->status = 1;
    TO_SMPC->pads = 0;
    TO_SMPC->end = 0xf0;
    COMMAND = 0x10;
    while (BUSY & 1) ;
    to[0] = FROM_SMPC->memory_0;
    to[1] = FROM_SMPC->memory_1;
    to[2] = FROM_SMPC->memory_2;
    to[3] = FROM_SMPC->memory_3;
}

/* 06025EE4: once for each picture: what's held, and what follows from it */
void read_input(void)
{
    char now[3];
    long held;
    Input *in = &input;
    Hidden *h = &ram_0608239C;
    History *history = (History *)&ram_060823B8;
    long before;
    int next;
    long n;
    char c;
    Pad *p;

    if ((in->unknown_1c = read_060261E0(&held, now)) != 2) read_060265D8(held, now);
    else {
        in->c2 = 0;
        in->c3 = 0;
        in->c4 = 0;
        in->c5 = 0;
        in->c6 = 0;
        in->c7 = 0;
        in->c8 = 0;
    }
    before = in->buttons_16;
    in->buttons_16 = held;
    if (~before & held & 8) {
        h->step = 1;
        h->once = 0;
        if ((held & 7) == 7) h->again = 1;
    }
    if ((held & 0x7000) == 0x7000) h->once = 1;
    if (h->stopped == 1) return;
    next = in->c0 + 1;
    next &= 15;
    if (next == in->c1) return;
    c = next;
    in->c0 = c;
    p = &in->pads[c];
    p->x = now[0];
    p->y = now[1];
    p->z = now[2];
    before = in->buttons_12;
    in->buttons_12 = held;
    p->held = held;
    p->pressed = ~before & held;
    p->let_go = ~held & before;
    repeat_buttons(in, p);
    repeat_buttons_fast(in, p);
    tap_buttons(in, p);
    hold_buttons(in, p);
    press_long(in, p);
    press_both(in, p);
    n = history->count;
    history->held[n] = held;
    n = n + 1;
    n &= 127;
    history->count = n;
}

/* 06026020: all that came since the last time, together; a demo's instead, if it's running */
void gather_input(void)
{
    Input *in = &input;
    Control *to = (Control *)ram_06082358;
    long held, pressed, let_go, repeated, repeated_fast, tapped;
    long held_on, tapped_twice, long_press, long_let_go, both_pressed;
    long last = in->c0;
    int n = in->c1;
    Pad *p;

    held = pressed = let_go = repeated = repeated_fast = tapped = held_on = tapped_twice = long_press = long_let_go = both_pressed = 0;
    if (last != n) {
        do {
            n++;
            n &= 15;
            p = &in->pads[(short)n];
            pressed |= p->pressed;
            let_go |= p->let_go;
            repeated |= p->repeated;
            repeated_fast |= p->repeated_fast;
            tapped |= p->tapped;
            held_on |= p->held_on;
            tapped_twice |= p->tapped_twice;
            long_press |= p->long_press;
            long_let_go |= p->long_let_go;
            both_pressed |= p->both_pressed;
        } while (last != n);
        in->c1 = n;
        held = p->held;
        to->held = held;
        to->pressed = pressed;
        to->let_go = let_go;
        to->repeated = repeated;
        to->repeated_fast = repeated_fast;
        to->tapped = tapped;
        to->held_on = held_on;
        to->tapped_twice = tapped_twice;
        to->long_press = long_press;
        to->long_let_go = long_let_go;
        to->both_pressed = both_pressed;
        to->x = p->x;
        to->y = in->unknown_20 == 0 ? p->y : -p->y;
        to->z = p->z;
        to->kind = in->unknown_1c;
    }
    if (ram_06084BD4 == 1) {
        Recorded *r = ram_06082394++;

        held = r->held;
        to->held = held;
        pressed = r->buttons[0] & ~8 | pressed & 8;
        to->pressed = pressed;
        to->let_go = r->buttons[1];
        to->repeated = r->buttons[2];
        to->repeated_fast = r->buttons[3];
        to->tapped = r->buttons[4];
        to->held_on = r->buttons[5];
        to->tapped_twice = r->buttons[6];
        to->long_press = r->buttons[7];
        to->long_let_go = r->buttons[8];
        to->both_pressed = r->buttons[9];
        to->x = r->x;
        to->y = r->y;
        to->z = r->z;
        to->kind = r->kind;
    }
    {
        struct Fire *k = &ram_06081FD8;

        if ((k->first | k->second) & pressed) in->unknown_14 = pressed;
    }
    {
        struct Fire *k = &ram_06081FD8;
        long both = k->first | k->second;

        if ((held & both) == both) in->unknown_18 = in->unknown_14;
        else in->unknown_18 = held;
    }
}

/* what the first controller holds, and its stick; gives back which kind it is: 0 for none, 1: buttons only, 2: with a stick */
int read_060261E0(long *held, char *stick)
{
    int kind = 0;
    int left = 31;
    Reply *p = (Reply *)0x20100023;
    int what = *(volatile unsigned char *)0x20100021;
    long count = what & 15;
    int size;
    long now, more;

    what ^= count;
    if (what == 0xf0) ;
    else if (what == 0x10) ;
    else if (what != 0) goto none;
    while (count-- != 0) {
        what = p->value;
        p++;
        left--;
        if (what == 0xff) continue;
        size = what & 15;
        what ^= size;
        if (size == 0) {
            size = p->value;
            p++;
            left--;
        }
        if (what == 0) {
            if (size >= 2 && left >= 2) {
                now = p[1].value << 8 | p[0].value;
                kind = 1;
            }
        } else if (what == 0x10) {
            if (size >= 5 && left >= 5) {
                kind = 2;
                now = p[1].value << 8 | p[0].value;
                stick[0] = 127 - p[2].value;
                stick[1] = 127 - p[3].value;
                stick[2] = 127 - p[4].value;
            }
        }
        p += size;
        left -= size;
        if (kind != 0) {
            while (count-- != 0) {
                size = p->value;
                p++;
                left--;
                if (size == 0xff) continue;
                size &= 15;
                if (size == 0) {
                    size = p->value;
                    p++;
                    left--;
                }
                p += size;
                left -= size;
            }
            if (left >= 4 && p[0].value == 0xf1 && p[1].value == 2) more = (p[3].value << 8 | p[2].value) << 16;
            else more = 0xffff0000;
            now |= more;
            *held = ~now;
            return kind;
        }
    }
none:
    *held = 0;
    return 0;
}

/* a held button counts as pressed again after 20 frames, and then each frame */
void repeat_buttons(Input *in, Pad *p)
{
    long *t = in->repeats;
    int n = 32;
    long held = p->held;
    long out = 0;
    long bit = 1;

    do {
        if (held & bit) {
            if ((*t)-- == 0) {
                out |= bit;
                *t = 0;
            }
        } else *t = 20;
        bit <<= 1;
        t++;
    } while (--n);
    out |= p->pressed;
    p->repeated = out;
}

/* every fourth frame */
void repeat_buttons_fast(Input *in, Pad *p)
{
    long *t = in->fast_repeats;
    int n = 32;
    long held = p->held, out = 0, bit = 1;

    do {
        if (held & bit) {
            if ((*t)-- == 0) {
                out |= bit;
                *t = 3;
            }
        } else *t = 0;
        bit <<= 1;
        t++;
    } while (--n);
    p->repeated_fast = out;
}

/* let go within 16 frames */
void tap_buttons(Input *in, Pad *p)
{
    long *t = in->taps;
    int n = 32;
    long pressed = p->pressed, let_go = p->let_go, out = 0, bit = 1;

    do {
        if (*t == 0) {
            if (pressed & bit) *t = 16;
        } else if (let_go & bit) {
            out |= bit;
            *t = 0;
        } else (*t)--;
        bit <<= 1;
        t++;
    } while (--n);
    p->tapped = out;
}

/* a second press within 12 pictures after the first is known by its bit, and as long as it is held */
void hold_buttons(Input *in, Pad *p)
{
    long *t = in->holds;
    int n = 32;
    long pressed = p->pressed, let_go = p->let_go, out = 0, twice = 0, bit = 1;

    do {
        if (*t == 0) {
            if (pressed & bit) *t = 12;
        } else if (*t > 0) {
            if (pressed & bit) {
                out |= bit;
                twice |= bit;
                *t = -1;
            } else (*t)--;
        } else {
            if (let_go & bit) *t = 0;
            else out |= bit;
        }
        bit <<= 1;
        t++;
    } while (--n);
    p->held_on = out;
    p->tapped_twice = twice;
}

/* the fire button held for 30 frames, until it's let go */
void press_long(Input *in, Pad *p)
{
    long now = 0, end = 0;
    long time = in->time;

    if (time == 0) {
        if (p->pressed & input.buttons[2]) time = 30;
    } else if (time > 0) {
        if (p->held & input.buttons[2]) {
            if (--time == 0) {
                now = -1;
                time = -1;
            }
        } else time = 0;
    } else {
        if (p->let_go & input.buttons[2]) {
            end = -1;
            time = 0;
        } else now = -1;
    }
    p->long_press = now;
    p->long_let_go = end;
    in->time = time;
}

/* two buttons pressed within three pictures of each other */
void press_both(Input *in, Pad *p)
{
    long out = 0;
    long time = in->both_time;

    if (time > 0) {
        if (p->let_go & input.buttons[11]) time = 0;
        else if (p->pressed & input.buttons[15]) {
            out = -1;
            time = 0;
        } else time--;
    } else if (time < 0) {
        if (p->let_go & input.buttons[15]) time = 0;
        else if (p->pressed & input.buttons[11]) {
            out = -1;
            time = 0;
        } else time++;
    } else {
        if (p->pressed & input.buttons[11]) {
            if (p->pressed & input.buttons[15]) out = -1;
            else time = 3;
        } else if (p->pressed & input.buttons[15]) time = -3;
    }
    p->both_pressed = out;
    in->both_time = time;
}

/* a stick made of the buttons: it goes faster the longer they're held, and back when they aren't */
void read_060265D8(long held, char *stick)
{
    Input *in = &input;
    long pushed;
    long n, now;

    pushed = held & 0xc0;
    n = in->c2;
    now = in->c6;
    if (in->c4) {
        if (pushed == 0) {
            n = 0;
            in->c4 = 0;
        }
    } else if (pushed != 0) {
        n = 0;
        in->c4 = 1;
    }
    n++;
    if (n > 15) n = 15;
    in->c2 = n;
    n = ram_06046274[n];
    if (pushed != 0) {
        if (held & 0x40) {
            now += n;
            if (now > 127) now = 127;
        } else if (held & 0x80) {
            now -= n;
            if (now < -128) now = -128;
        }
    } else if (now < 0) {
        now += n;
        if (now > 0) now = 0;
    } else if (now > 0) {
        now -= n;
        if (now < 0) now = 0;
    }
    in->c6 = now;
    stick[0] = now;
    pushed = held & 0x30;
    n = in->c3;
    now = in->c7;
    if (in->c5) {
        if (pushed == 0) {
            n = 0;
            in->c5 = 0;
        }
    } else if (pushed != 0) {
        n = 0;
        in->c5 = 1;
    }
    n++;
    if (n > 15) n = 15;
    in->c3 = n;
    n = ram_06046274[n];
    if (pushed != 0) {
        if (held & 0x10) {
            now += n;
            if (now > 127) now = 127;
        } else if (held & 0x20) {
            now -= n;
            if (now < -128) now = -128;
        }
    } else if (now < 0) {
        now += n;
        if (now > 0) now = 0;
    } else if (now > 0) {
        now -= n;
        if (now < 0) now = 0;
    }
    in->c7 = now;
    stick[1] = now;
}

void usual_buttons(void)
{
    input.buttons[0] = 1;
    input.buttons[1] = 2;
    input.buttons[2] = 7;
    input.buttons[3] = 8;
    input.buttons[4] = 32;
    input.buttons[5] = 16;
    input.buttons[6] = 64;
    input.buttons[7] = 128;
    input.buttons[11] = 0x800;
    input.buttons[12] = 0x1000;
    input.buttons[13] = 0x2000;
    input.buttons[14] = 0x4000;
    input.buttons[15] = 0x8000;
}

void keep_buttons(void)
{
    int n = 16;
    long *from = input.buttons, *to = input.kept_buttons;

    do {
        *to = *from;
        to++;
        from++;
    } while (--n);
}

void take_back_buttons(void)
{
    int n = 16;
    long *from = input.kept_buttons, *to = input.buttons;

    do {
        *to = *from;
        to++;
        from++;
    } while (--n);
}

/* what of the controllers isn't known yet, or not held */
void clear_input_06025E24(void)
{
    Input *in = &input;
    long *p = ram_06082358;
    long *repeats, *fast_repeats, *taps, *holds;
    int n;

    SMPC_70->b9 = 0;
    SMPC_70->b11 = 0;
    SMPC_70->b15 = 0;
    SMPC_70->b13 = 0;
    in->c0 = in->c1 = 0;
    in->c2 = in->c3 = 0;
    in->c4 = in->c5 = 0;
    in->buttons_12 = in->buttons_16 = -1;
    in->c6 = in->c7 = in->c8 = 0;
    p[0] = p[1] = p[2] = p[3] = p[4] = p[5] = p[6] = p[7] = p[8] = p[9] = p[10] = 0;
    p[11] = p[12] = p[13] = 0;
    p[14] = 0;
    repeats = in->repeats;
    fast_repeats = in->fast_repeats;
    taps = in->taps;
    holds = in->holds;
    n = 32;
    do {
        *repeats++ = 20;
        *fast_repeats++ = *taps++ = *holds++ = 0;
    } while (--n);
    in->time = 0;
    in->both_time = 0;
    in->unknown_14 = 0;
    in->unknown_18 = 0;
    ram_060823B8 = 0;
}

/* where the menu of the settings stands: which line each of them is on now */
void find_settings(Settings *t)
{
    unsigned long i, n;
    long mask;

    t->line = 0;
    i = 0;
    while (input.unknown_20 != ram_00237EF0[i]) i++;
    t->kind = i;
    t->sound = (smpc_memory[2] & 2) >> 1;
    i = 0;
    while (ram_06081D1E != ram_00237F00[i]) i++;
    t->unknown_30 = i;
    t->unknown_34 = 0;
    for (n = 0; n < 8; n++) {
        mask = ram_00237F0C[n];
        for (i = 0; i < 6; i++) {
            if (input.buttons[ram_00237F2C[i]] & mask) break;
        }
        t->buttons[n] = i;
    }
}
