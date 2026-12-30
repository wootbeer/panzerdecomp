/* 0602F1D0: what can be aimed at; starting the second processor, and talking to the sound driver through its memory. */
#include "machine.h"

typedef unsigned char Byte;
typedef unsigned short Word;

typedef struct { void *a; short *flags; void *b, *d; long at[3]; } Target;
typedef struct { long a, b, c, d; } Command;                    /* only the first two are used */
typedef struct { void *data; short f4; char voices, f7; } Song;
typedef struct { short what; char how, value; } Entry;

typedef struct { short x, y; } Point;
typedef struct { short left, top, right, bottom; } Frame;

typedef struct { char track, last, unknown_02, unknown_03; } Track;

typedef struct { void (*routine)(long, long, long, long); long with[4]; } Job;
extern Job job;

#define COMMAND (*(volatile unsigned char *)0x2010001f)
#define BUSY (*(volatile unsigned char *)0x20100063)
extern unsigned char smpc_memory[4];
extern char ram_06048AC8[];
extern long ram_06048AC0[2];
void load_file(char *name, void *to);
void set_sound_mode(int mode);
void clear_commands(void);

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
typedef struct { char what, unknown_01, f2, f3, f4, f5, f6, f7; long rest[2]; } ByteCommand;
extern short place_states[8];
extern char free_places[7], free_place_count;
void read_sound_status(long *status);
char find_playing(short what);
void fatal(int a, int b);
void add_command(Command *c);
void run_second_processor(void);
void silence_song(void);
void step_song(void);
void step_06086D1B(void);
void unsilence_song(void);
int places_free(int first, int n);
typedef struct { char unknown_00, unknown_01, unknown_02[4], volume; } Files;
extern Files files;
#define PLACE(n) (*(volatile long *)(0x25a00700 + (n) * 16))
#define VOLUME(v) (v << 13 | v << 5 | 0x80000000)
void find_free_places(void);
void play_sounds(void);
void change_sound(void);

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
    *(Byte *)0x20100063 = 1;
    *(volatile char *)0x2010001f = 3;
    (*(void (**)(int, void (*)(void)))0x06000310)(0x94, run_second_processor);
    while (*(volatile Byte *)0x20100063 & 1) ;
    *(Byte *)0x20100063 = 1;
    *(volatile char *)0x2010001f = 2;
}

/* what the second processor does: it waits for a job, and does it */
void run_second_processor(void)
{
    Job *j = (Job *)((long)&job | 0x20000000);
    volatile unsigned char *flags = (volatile unsigned char *)0xfffffe11;
    unsigned char c;

    set_imask(15);
    *(volatile char *)0xfffffe10 = 1;
    c = *flags;
    *flags = 0;
    *(volatile unsigned short *)0x21800000 = 0xffff;
    while (1) {
        long *a;

        if ((*flags & 0x80) == 0x80) {
            *flags = 0;
        } else continue;
        a = j->with;
        j->routine(a[0], a[1], a[2], a[3]);
        *(volatile unsigned short *)0x21800000 = 0xffff;
    }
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

/* 0602F3AC: the driver is put into the sound processor's memory, and started */
void load_sound_driver(void)
{
    long *p;
    int n;

    while (BUSY & 1) ;
    BUSY = 1;
    COMMAND = 7;
    *(volatile char *)0x25b00400 = 2;
    p = (long *)0x25a00000;
    n = 11264;
    while (n) {
        *p++ = 0;
        *p++ = 0;
        n -= 2;
    }
    load_file(ram_06048AC8, (void *)0x25a00000);
    while (BUSY & 1) ;
    BUSY = 1;
    COMMAND = 6;
    n = (smpc_memory[2] & 2) >> 1;
    set_sound_mode(ram_06048AC0[n]);
    clear_commands();
    last_sound = 0;
    first_sound = 31;
    sounds[0].what = -1;
    sounds[first_sound].what = -1;
    song = 0;
    ram_06086D19 = 0;
    ram_06086D1A = 1;
    ram_06086D1B = 0;
    ram_06086D18 = 0;
    ram_06086D1D = 0;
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

#pragma inline(wait)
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

void wait(void)
{
    volatile int n = 60;

    while (n--) ;
}
/* 0602F65A: for each picture: at most seven commands go to the sound driver, unless it is being started */
void send_commands(void)
{
    long *to;
    Command *c;
    int n;

    if (ram_06086D19) {
        command_first = command_last;
        step_song();
        return;
    }
    if (ram_06086D1B) {
        command_first = command_last;
        step_06086D1B();
        return;
    }
    to = (long *)0x25a00704;
    c = &commands[command_first];
    n = 7;
    while (command_first != command_last) {
        if (--n < 0) return;
        if ((command_first = command_first + 1 & 63) == 0) c = commands;
        else c++;
        *to-- = c->b;
        wait();
        *to = c->a;
        wait();
        to += 5;
    }
}

/* 0602F720: a song is started: one step each time */
void step_song(void)
{
    volatile long *p = (volatile long *)0x25a00700;
    volatile long *q;

    switch (ram_06086D19) {
    case 1:
        *p = 0x0d000000;
        ram_06086D19++;
        break;
    case 2:
        if (places_free(0, 1) == 1) {
            *p = 0x87000001;
            q = (volatile long *)0x25a00710;
            *q = 0x87000101;
            q += 4;
            *q = 0x87000201;
            ram_06086D19++;
        }
        break;
    case 3:
        if (places_free(0, 3) == 1) {
            *p = 0x0c000000;
            ram_06086D19++;
        }
        break;
    case 4:
        if (places_free(0, 1) == 1) {
            *p = song->f4 << 8 | 0x08000000;
            ram_06086D19++;
        }
        break;
    case 5:
        if (places_free(0, 1) == 1) {
            unsilence_song();
            *p = 0x83000000;
            ram_06086D19++;
        }
        break;
    case 65:
        if (places_free(0, 1) == 1) {
            *p = 0x87000000;
            q = (volatile long *)0x25a00710;
            *q = 0x87000100;
            q += 4;
            *q = 0x87000200;
            if (ram_06086D18) {
                Files *f = &files;

                f->unknown_01 = ram_06086D18;
                ram_06086D18 = 0;
            }
            ram_06086D19 = 0;
            ram_06086D1A = 1;
        }
        break;
    default:
        ram_06086D19++;
        break;
    }
}

/* 0602F84A: the same for what the driver plays by itself */
void step_06086D1B(void)
{
    switch (ram_06086D1B) {
    case 1:
        PLACE(0) = 0x0d000000;
        PLACE(1) = VOLUME(files.volume);
        PLACE(2) = 0x81001f0f;
        ram_06086D1B++;
        break;
    case 2:
        if (places_free(0, 3) == 1) {
            PLACE(0) = 0x87000001;
            PLACE(1) = 0x87000101;
            PLACE(2) = 0x87000201;
            PLACE(3) = VOLUME(files.volume);
            PLACE(4) = 0x81001f0f;
            ram_06086D1B++;
        }
        break;
    case 3:
        if (places_free(0, 5) == 1) {
            PLACE(0) = 0x0c000000;
            PLACE(1) = VOLUME(files.volume);
            PLACE(2) = 0x81001f0f;
            ram_06086D1B++;
        }
        break;
    case 4:
        if (places_free(0, 3) == 1) {
            PLACE(0) = ram_06086D1C << 8 | 0x83000000;
            PLACE(1) = VOLUME(files.volume);
            PLACE(2) = 0x81001f0f;
            ram_06086D1B++;
        }
        break;
    case 64:
        if (places_free(0, 3) == 1) {
            PLACE(0) = 0x87000000;
            PLACE(1) = 0x87000100;
            PLACE(2) = 0x87000200;
            PLACE(3) = VOLUME(files.volume);
            PLACE(4) = 0x81001f0f;
            ram_06086D1B++;
        }
        break;
    case 65:
        if (places_free(0, 5) == 1) {
            PLACE(0) = VOLUME(files.volume);
            PLACE(1) = 0x81001f0f;
            ram_06086D1B = 0;
        }
        break;
    default:
        ram_06086D1B++;
        break;
    }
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

void init_sound_lists(void)
{
    find_free_places();
    play_sounds();
    change_sound();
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

/* 0602FAE8: which of the seven places have come to their end */
void find_free_places(void)
{
    ByteCommand c;
    int i, first = 0, last = 6;

    read_sound_status((long *)place_states);
    i = 0;
    do {
        if (place_states[i] == 0) {
            playing[i].what = -1;
            free_places[first++] = i;
        } else {
            free_places[last--] = i;
            if ((unsigned char)place_states[i]) {
                c.what = 2;
                c.f2 = i;
                c.f3 = 0;
                c.f4 = 0;
                c.f5 = 0;
                c.f6 = 0;
                c.f7 = 0;
                add_command((Command *)&c);
            }
        }
    } while (++i < 7);
    free_place_count = first;
}

/* 0602FBAC: the sounds that wait are played, as long as a place is free */
void play_sounds(void)
{
    ByteCommand c;
    int left = free_place_count;
    Entry *s = sounds;
    int i;
    Track *t;

    while (s->what != -1) {
        if (left == 0) return;
        i = find_playing(s->what);
        if (i == -1) {
            i = free_places[--left];
        }
        if (s->value != playing[i].value) {
            c.what = 5;
            c.f2 = i;
            c.f3 = s->value;
            c.f4 = 0;
            c.f5 = 0;
            c.f6 = 0;
            c.f7 = 0;
            add_command((Command *)&c);
        }
        t = (Track *)ram_06086C54 + s->what;
        c.what = 1;
        c.f2 = i;
        c.f3 = t->track;
        c.f4 = t->last;
        c.f5 = t->unknown_02;
        c.f6 = 0;
        c.f7 = 0;
        add_command((Command *)&c);
        playing[i].what = s->what;
        s++;
    }
}

/* 0602FC96: the last wish about a sound that is playing */
void change_sound(void)
{
    union { ByteCommand b; struct { short what, to, value; } w; } c;
    Entry *w = &sounds[31];
    int i;

    while (w->what != -1) {
        i = find_playing(w->what);
        if (i != -1) {
            switch (w->how) {
            case 2:
            case 3:
            case 4:
                c.b.what = w->how;
                c.b.f2 = i;
                c.b.f3 = 0;
                c.b.f4 = 0;
                c.b.f5 = 0;
                c.b.f6 = 0;
                c.b.f7 = 0;
                add_command((Command *)&c);
                break;
            case 5:
                c.b.what = 5;
                c.b.f2 = i;
                c.b.f3 = w->value;
                c.b.f4 = 0;
                c.b.f5 = 0;
                c.b.f6 = 0;
                c.b.f7 = 0;
                add_command((Command *)&c);
                break;
            case 7:
                c.w.what = 0x700;
                c.w.to = i << 16;
                c.w.value = w->value;
                add_command((Command *)&c);
                break;
            }
            return;
        }
        w--;
    }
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

void play_track(short n)
{
    Track *t;

    t = (Track *)ram_06086C54 + n, ram_06086D1D = 2;
    *(long *)0x25a00774 = t->last << 24;
    *(long *)0x25a00770 = t->track | 0x1000700;
}

void stop_track(void)
{
    ram_06086D1D = 1;
}
