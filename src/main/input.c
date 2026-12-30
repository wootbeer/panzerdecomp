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
