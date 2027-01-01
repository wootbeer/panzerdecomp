/* A film made by the game itself: the title has one before it and each demonstration is one. Tracks say what begins at which frame,
   and one more has the sounds. */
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
typedef struct { long wait, show, picture; short at[2]; } Scene;     /* pictures shown one after the other (main/reel.c) */
typedef struct { TASK Task *parent; Scene *scenes; } Reel;
extern Fade ram_060825BC;
extern Sound sounds[32];
extern short last_sound, first_sound;
extern char ram_06081D1A, ram_06086D19, ram_06086D1B;
extern long ram_06084BD8, film_length;             /* in frames */
extern SoundEvent film_sounds[];
extern Track film_tracks[];
Task *add_task(void *parent, void *routine);
void fade_06028050(Fade *f, unsigned short from, unsigned short to, int time);
void set_length(Demo *t);
void add_tracks(Demo *t);
#pragma inline(set_length)
void step_sound_track(SoundTrack *t);
void step_later_sound(Later *t);
#define PART(n) (((n) >> 20) + 16)
#define NOW(f) (PART((f).blue) << 10 | PART((f).green) << 5 | PART((f).red) | 0x8000)
#define PLAY(n, loud) if (1) { \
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
