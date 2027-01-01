/* 06090000: the demonstration before the title, a film made by the game itself: several tracks say what begins at which frame */
#include "task.h"
#include "drawing.h"
#include "plane.h"
typedef struct { short what; char side, volume; } Sound;
typedef struct { long red, green, blue; } Fade;
typedef struct {
    char unknown_00[4];
    short picture;                      /* 04 */
    unsigned short control, mode;       /* 06 */
    short unknown_0a;
    unsigned short colour, how;         /* 0C */
    char unknown_10[10];
    short at[8];                        /* 1A: four corners */
    long place[3], second[3];           /* 2C */
} Sprite;
typedef struct { long time; TaskRoutine what; } Event;         /* time: the frame; below 0: the end */
typedef struct { Event *first; long unknown_04; } Track;
typedef struct { short time, what, how, volume, is_later; } SoundEvent;     /* how: 0 stop it, 1 play it, 2 as loud as volume says */
#define TASK \
    TaskRoutine routine; \
    Task *next; \
    void *memory; \
    char unknown_0c, step, unknown_0e[2];
typedef struct {
    TASK
    Task *parent;
    long length;                        /* 14: in frames */
    long unknown_18[3];
    Track *tracks;                      /* 24 */
    long now;                           /* 28: the frame */
    char unknown_2c[136];
    SoundEvent *sound;                  /* B4 */
} Demo;
typedef struct {
    TASK
    Demo *demo;
    long unknown_14;
    Event *event;                       /* 18: the next */
    long unknown_1c;
    TaskRoutine what;                   /* 20: what goes on now */
} Playing;
typedef struct {
    TASK
    Demo *demo;
    char unknown_14[160];
    SoundEvent *event;                  /* B4 */
} SoundTrack;
typedef struct { TASK Task *parent; short what, how, volume; } Later;
typedef struct { TASK Task *parent; char unknown_14[24]; Sprite top, bottom; } Bars;
extern Fade ram_060825BC;
extern Sound sounds[32];
extern short last_sound, first_sound;
extern char ram_06081D1A, ram_06086D19, ram_06086D1B;
extern long ram_06084BD8, ram_06095A40;
extern TaskRoutine ram_06095A38[], ram_0609545C[];
extern SoundEvent ram_06095A44[];
extern Track ram_06095AB8[];
extern Picture ram_06095C28[];
Task *add_task(void *parent, void *routine);
void fade_06028050(Fade *f, unsigned short from, unsigned short to, int time);
void set_length(Demo *t);
void add_tracks(Demo *t);
#pragma inline(set_length)
void step_sound_track(SoundTrack *t);
void step_later_sound(Later *t);
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)
#define PLAY(n, loud) { \
    Sound *s = &sounds[last_sound++]; \
    s->what = n; \
    s->side = 0; \
    s->volume = loud; \
    sounds[last_sound].what = -1; \
}
#define STOP(n) { \
    Sound *s = &sounds[first_sound--]; \
    s->what = n; \
    s->side = 2; \
    s->volume = 0; \
    sounds[first_sound].what = -1; \
}

void start_06090000(Task *t)
{
    pictures = ram_06095C28;
    parts = (void *)0x280000;
    ram_0607FD40 = step_060117D4;
    ram_0608681C.shot = DragonShot;
    ram_0608681C.ray = DragonRay2;
    start_song(0, 2);
    ram_06081D1A = 0;
    init_collisions();
    add_task_list(t, ram_0603EF7C);
    add_task_list(t, ram_06095A38);
    add_task_list(t, ram_0609545C);
}

/* a black bar at the top and at the bottom, as in a cinema */
#pragma inline(add_entry)
static void add_entry(Drawn *d, short depth)
{
    Entry *n = d->next;

    n->depth = depth;
    n->first = d->last;
    n->last = d->last;
    d->next++;
    d->count++;
}

void draw_bars(Bars *t)
{
    Sprite *a = &t->top, *b = &t->bottom;
    Drawn *d;
    Command *c;

    switch (t->step) {
    case 0:
        a->control = b->control = 0x1004;
        a->mode = b->mode = 0xe8;
        a->colour = b->colour = 0x8000;
        a->at[0] = 176;
        a->at[1] = 112;
        a->at[2] = 176;
        a->at[3] = 72;
        a->at[4] = -176;
        a->at[5] = 72;
        a->at[6] = -176;
        a->at[7] = 112;
        b->at[0] = 176;
        b->at[1] = -72;
        b->at[2] = 176;
        b->at[3] = -112;
        b->at[4] = -176;
        b->at[5] = -112;
        b->at[6] = -176;
        b->at[7] = -72;
        break;
    case 1:
        break;
    }
    d = &drawn;
    c = d->command++;
    c->control = a->control;
    c->mode = a->mode;
    c->colour = a->colour;
    c->xa = a->at[0];
    c->ya = -a->at[1];
    c->xb = a->at[2];
    c->yb = -a->at[3];
    c->xc = a->at[4];
    c->yc = -a->at[5];
    c->xd = a->at[6];
    c->yd = -a->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 1);
    d = &drawn;
    c = d->command++;
    c->control = b->control;
    c->mode = b->mode;
    c->colour = b->colour;
    c->xa = b->at[0];
    c->ya = -b->at[1];
    c->xb = b->at[2];
    c->yb = -b->at[3];
    c->xc = b->at[4];
    c->yc = -b->at[5];
    c->xd = b->at[6];
    c->yd = -b->at[7];
    d->last = ((long)c - COMMANDS) >> 3;
    d->commands++;
    add_entry(d, 1);
}

void say_it_is_over(Task *t)
{
    ram_06084BD8 = 1;
}

void end_06090278(Task *t)
{
    t->routine = 0;
}

void step_demo(Demo *t)
{
    switch (t->step) {
    case 0:
        set_length(t);
        t->now = 0;
        add_tracks(t);
        add_task(t, step_sound_track);
        t->step++;
        break;
    case 1:
        t->now++;
        if (t->now == t->length - 1) t->step++;
        break;
    case 2:
        break;
    }
}

/* one track: each event goes on until the next */
void step_track(Playing *t)
{
    while (t->event->time == t->demo->now) {
        t->step = 0;
        t->what = t->event->what;
        t->event++;
    }
    if (t->what) t->what((Task *)t);
    if (t->event->time < 0) t->routine = 0;
}

void fade_out_0609032E(Task *t)
{
    fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
    t->routine = 0;
}

void step_sound_track(SoundTrack *t)
{
    SoundEvent *e;

    switch (t->step) {
    case 0:
        t->event = ram_06095A44;
        t->step++;
        break;
    case 1:
        break;
    }
    while (t->event->time == t->demo->now) {
        e = t->event;
        if (e->is_later == 1) {
            Later *l = (Later *)add_task(t, step_later_sound);

            l->what = e->what;
            l->how = e->how;
            l->volume = e->volume;
        } else {
            switch (e->how) {
            case 0:
                STOP(e->what)
                break;
            case 1:
                if (e->what >= 0) PLAY(e->what, 127)
                break;
            case 2:
                if (e->what >= 0) PLAY(e->what, e->volume)
                break;
            }
        }
        t->event++;
    }
    if (t->event->time < 0) t->routine = 0;
}

void set_length(Demo *t)
{
    t->length = ram_06095A40;
}

void add_tracks(Demo *t)
{
    Event *first;

    for (t->tracks = ram_06095AB8; (first = t->tracks->first) != 0; t->tracks++) {
        Playing *p = (Playing *)add_task(t, step_track);

        p->event = first;
        p->unknown_1c = t->tracks->unknown_04;
    }
}

/* a sound that waits until no song is being changed */
void step_later_sound(Later *t)
{
    if (!ram_06086D19 && !ram_06086D1B) {
        switch (t->how) {
        case 0:
            STOP(t->what)
            break;
        case 1:
            if (t->what >= 0) PLAY(t->what, 127)
            break;
        case 2:
            if (t->what >= 0) PLAY(t->what, t->volume)
            break;
        }
        t->routine = 0;
    }
}
