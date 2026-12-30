/* 060250EC: the menu of the settings. */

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

typedef struct {
    void (*routine)();
    long unknown_04[2];
    char unknown_0c, step, unknown_0e[2];
    void *parent;                       /* 10 */
    long unknown_14, place;             /* 14 */
    short at[2];                        /* 1C: the mark */
    long line, kind, unknown_28, sound, unknown_30, unknown_34, unknown_38;     /* 20 */
    long buttons[8];                    /* 3C */
} Settings;

typedef struct {
    long red, green, blue;              /* 00: now, 16.16 */
    long red_step, green_step, blue_step;
    short to_red, to_green, to_blue, left;
    char over;                          /* 20 */
} Fade;

typedef struct {
    short unknown_00[7], ramctl;
    long cycle_a0, cycle_a1, cycle_b0, cycle_b1;        /* 10 */
    char unknown_20[0xc0];
    short kinds;                        /* E0 */
    char unknown_e2[14];
    short order_f0, order_f2, order_f4, order_f6;
    short planes_f8, planes_fa, planes_fc, unknown_fe;
    short mix_a, mix_b, mix_c, mix_d;   /* 100 */
    short unknown_108;
    char unknown_10a[8];
    short shifted;                      /* 112: which planes the second fade is for */
    char unknown_114[12];
} Registers;                            /* 288 bytes */

typedef struct { char *address; short size, unknown_06; } Picture;
typedef struct { char unknown_00[3], last, first, done; } Files;

extern Input input;
extern Registers *registers;
extern char changed, ram_06081D1E;
extern unsigned char smpc_memory[4];
extern Files files;
extern Fade ram_060825BC;
extern Picture *pictures;
extern char ram_06046210[];
extern short ram_00237A0C[];            /* how high the mark is at each place */
extern long ram_00237EF0[], ram_00237F00[], ram_00237F0C[], ram_00237F2C[];

void queue_file(char *name, void *to);
int copy_later(void *from, void *to, int n);
void init_display_06004B8C(void);
void ram_06027ED0(void *from);
void fade_06028050(Fade *f, unsigned short from, unsigned short colour, int n);
void *add_task(void *parent, void *routine);
void step_06025C36();
void ram_0602537C(Settings *t);
void find_settings(Settings *t);

/* the shift that a fade has come to, as a colour */
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)

/* loads what the menu needs */
void start_options(Settings *t)
{
    switch (t->step) {
    case 0:
        queue_file(ram_06046210, (void *)0x25c28740);
        pictures = (Picture *)0x26c66c;
        copy_later((void *)0x236a00, (void *)0x25f00000, 0x800);
        init_display_06004B8C();
        registers->order_f0 = 0x607;
        registers->order_f2 = 0x707;
        registers->order_f4 = 0x707;
        registers->order_f6 = 0x707, changed = 1;
        ram_06027ED0((void *)0x237a00);
        registers->kinds = registers->kinds & ~0x3000 | 0x1000, changed = 1;
        registers->kinds = registers->kinds & ~0x700 | 0x600, changed = 1;
        {
            Registers *r = registers;

            r->mix_a = 16;
            r->mix_b = 0;
            r->mix_c = 0;
            r->mix_d = 0;
        }
        changed = 1;
        t->place = 5;
        t->at[0] = -168;
        t->at[1] = ram_00237A0C[t->place];
        t->unknown_14 = 0;
        find_settings(t);
        t->step++;
    case 1:
        if (files.last != files.done) break;
        fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
        add_task(t, step_06025C36);
        t->routine = ram_0602537C;
        t->step = 0;
        break;
    }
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
    n = t->unknown_34 = 0;
    for (; n < 8; n++) {
        mask = ram_00237F0C[n];
        for (i = 0; i < 6; i++) {
            if (input.buttons[ram_00237F2C[i]] & mask) break;
        }
        t->buttons[n] = i;
    }
}
