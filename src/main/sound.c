/* 0602F1D0: what can be aimed at; starting the second processor, and talking to the sound driver through its memory. */
typedef unsigned char Byte;
typedef unsigned short Word;

typedef struct { void *a; short *flags; void *b, *d; long at[3]; } Target;
typedef struct { long a, b, c, d; } Command;                    /* only the first two are used */
typedef struct { void *data; short f4; char voices, f7; } Song;
typedef struct { short what, how; } Entry;

typedef struct { short x, y; } Point;
typedef struct { short left, top, right, bottom; } Frame;

typedef struct { char track, last, unknown[2]; } Track;

extern Target targets[256], *last_target;
int see_point(long *at, short *on_screen);
extern short command_last, command_first;
extern Command commands[64];
extern Entry playing[7];
extern Entry sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound, first_sound;
extern Song *song;
extern void *ram_06086C54;
extern char ram_06086D18, ram_06086D19, ram_06086D1A, ram_06086D1B, ram_06086D1C, ram_06086D1D;
void fatal(int a, int b);
void add_command(Command *c);
void ram_0602F308(void);
void silence_song(void);
void ram_0602FAE8(void);
void ram_0602FBAC(void);
void ram_0602FC96(void);

/* the first one that is seen within the frame; the list is empty after that */
Target *find_target(Frame *frame)
{
    Target *t;
    short at[2];

    for (t = targets; t != last_target; t++) {
        if (*t->flags & 4) continue;
        if (see_point(t->at, at)) {
            if (at[0] > frame->left && at[0] < frame->right && at[1] < frame->top && at[1] > frame->bottom) {
                last_target = targets;
                return t;
            }
        }
    }
    last_target = targets;
    return 0;
}

int add_target(void *a, void *b, short *flags, void *d, long *at)
{
    Target *t = last_target++;

    if (t == &targets[256]) {
        last_target--;
        return 0;
    }
    t->a = a;
    t->flags = flags;
    t->b = b;
    t->d = d;
    t->at[0] = at[0];
    t->at[1] = at[1];
    t->at[2] = at[2];
    return 1;
}

void start_second_processor(void)
{
    char c;

    *(volatile Byte *)0xfffffe10 = 1;
    c = *(volatile char *)0xfffffe11;
    *(volatile char *)0xfffffe11 = 0;
    while (*(volatile Byte *)0x20100063 & 1) ;
    *(volatile Byte *)0x20100063 = 1;
    *(volatile char *)0x2010001f = 3;
    (*(void (**)(int, void (*)(void)))0x06000310)(0x94, ram_0602F308);
    while (*(volatile Byte *)0x20100063 & 1) ;
    *(volatile Byte *)0x20100063 = 1;
    *(volatile char *)0x2010001f = 2;
}

/* what the cache holds of this memory is forgotten */
void purge_cache(unsigned long at, int n)
{
    unsigned long end;

    at |= 0x40000000;
    end = at + n;
    at &= ~15;
    do {
        *(long *)at = 0;
        at += 16;
    } while (at < end);
}

int start_song(int n, int how)
{
    Song *s = (Song *)0x26c5ec + n;

    if (ram_06086D1A) {
        if (song) silence_song();
        song = s;
        ram_06086C54 = s->data;
        ram_06086D19 = 1;
        ram_06086D1A = 0;
        ram_06086D18 = how;
        return 1;
    }
    return 0;
}

int ask_06086D1B(char what)
{
    if (ram_06086D1B) return 0;
    ram_06086D1B = 1;
    ram_06086D1C = what;
    return 1;
}

void set_sound_mode(int mode)
{
    struct { char f0, f1, f2, f3, f4, f5, f6, f7; long rest[2]; } c;

    *(Byte *)0x25a00483 = mode;
    if (mode == 0) {
        c.f0 = 0x81;
        c.f2 = 31;
        c.f3 = 15;
        c.f4 = 0;
        c.f5 = 0;
        c.f6 = 0;
        c.f7 = 0;
        add_command((Command *)&c);
    }
}

#pragma inline(wait)
void wait(void)
{
    volatile int n = 60;

    while (n--) ;
}

void read_sound_status(long *status)
{
    long *to = status, *from = (long *)0x25a00780;

    *to = *from++;
    to++;
    wait();
    *to = *from++;
    to++;
    wait();
    *to = *from++;
    to++;
    wait();
    *to = *from;
}

void init_sound_lists(void)
{
    ram_0602FAE8();
    ram_0602FBAC();
    ram_0602FC96();
    last_sound = 0;
    first_sound = 31;
    sounds[0].what = -1;
    sounds[first_sound].what = -1;
}

void add_command(Command *c)
{
    int next = command_last + 1 & 63;

    if (next == command_first) fatal(0, 0);
    commands[next].a = c->a;
    commands[next].b = c->b;
    command_last = next;
}

/* of all eight */
void set_volume(int volume)
{
    struct { short what, how, f4, f6; long rest[2]; } c, *q;

    c.what = volume << 8;
    q = &c;
    q->f4 = q->f6 = 0;
    c.how = 0;
    add_command((Command *)&c);
    c.how = 0x100;
    add_command((Command *)&c);
    c.how = 0x200;
    add_command((Command *)&c);
    c.how = 0x300;
    add_command((Command *)&c);
    c.how = 0x400;
    add_command((Command *)&c);
    c.how = 0x500;
    add_command((Command *)&c);
    c.how = 0x600;
    add_command((Command *)&c);
    c.how = 0x700;
    add_command((Command *)&c);
}

void play_track(short n)
{
    ram_06086D1D = 2;
    *(long *)0x25a00774 = ((Track *)ram_06086C54)[n].last << 24;
    *(long *)0x25a00770 = ((Track *)ram_06086C54)[n].track | 0x1000700;
}

void stop_track(void)
{
    ram_06086D1D = 1;
}

char find_playing(short what)
{
    int i;
    Entry *e;

    for (i = 0, e = playing; i < 7; i++, e++) {
        if (what == e->what) return i;
    }
    return -1;
}

void clear_commands(void)
{
    Command *c = commands;
    int n;

    command_last = command_first = 0;
    n = 64;
    while (n--) {
        c->a = 0;
        c->b = 0;
        c++;
    }
}

void unsilence_song(void)
{
    Byte *p = (Byte *)0x25a00504;
    int n = song->voices;

    while (n--) {
        *p = 128;
        p += 8;
    }
}

void silence_song(void)
{
    Byte *p = (Byte *)0x25a00504;
    int n = song->voices;

    while (n--) {
        *p = 0;
        p += 8;
    }
}

/* are n places of the driver's list free? */
int places_free(int first, int n)
{
    char *p = (char *)0x25a00700 + first * 16;

    do {
        if (*p) return 0;
        p += 16;
    } while (--n);
    return 1;
}

void read_driver_versions(long *a, long *b)
{
    a[0] = *(volatile long *)0x25a00400;
    a[1] = *(volatile long *)0x25a00404;
    a[2] = *(volatile long *)0x25a00408;
    a[3] = *(volatile long *)0x25a0040c;
    a[4] = *(volatile Word *)0x25a00412 << 16 | *(volatile Word *)0x25a00414;
    b[0] = *(volatile long *)0x25a00440;
    b[1] = *(volatile long *)0x25a00444;
    b[2] = *(volatile long *)0x25a00448;
    b[3] = *(volatile long *)0x25a0044c;
    b[4] = *(volatile long *)0x25a00450;
    b[5] = *(volatile long *)0x25a00454;
}

void put_0602FEC0(void)
{
    *(volatile long *)0x25a00774 = 0x01000000;
    *(volatile long *)0x25a00770 = 0x01000700;
}

void step_06086D1D(void)
{
    volatile long *p;

    if (places_free(7, 1) == 1) {
        p = (volatile long *)0x25a00770;
        switch (ram_06086D1D) {
        case 1:
            *p = 0x82000f00;
            ram_06086D1D = 0;
            break;
        case 2:
            if (*(volatile Word *)0x25a0078e == 0) ram_06086D1D++;
            break;
        case 22:
            *p = 0x82000000;
            ram_06086D1D = 0;
            break;
        default:
            ram_06086D1D++;
            break;
        }
    }
}
