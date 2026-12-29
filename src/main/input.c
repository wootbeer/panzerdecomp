/* 06025DA8, 0602636A: the controllers: what the buttons mean, repeats, taps and long presses. */

typedef struct {
    long unknown_00;
    long held, pressed, let_go;         /* 04, a bit for each button */
    long repeated, repeated_fast, tapped;       /* 10 */
    long unknown_1c[2];
    long long_press, long_let_go;       /* 24: of the fire button */
} Pad;

typedef struct {
    char unknown_00[32];
    long unknown_20;
    long time;                          /* 24: the fire button's */
    long unknown_28;
    long repeats[32], fast_repeats[32], taps[32], unknown_1ac[32];      /* 2C */
    long buttons[16];                   /* 22C: which does what */
    long kept_buttons[16];              /* 26C */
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

extern Input input;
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
