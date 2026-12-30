/* 0602EB06: the hidden codes of the title and the menu. Each plays a sound when it is entered. */
#include "task.h"

typedef struct { short what; char side, volume; } Sound;

extern Sound sounds[32];        /* waiting to be played; what -1: no more */
extern short last_sound;
extern long invincible, round, frames_per_picture, rolling_mode, logo_a, logo_b, extra_weapons_abc, extra_weapons_xyz, dragon_only_open, rider_only;
extern long ram_06084BA8;
extern short dragon_only;
extern unsigned char language;
typedef struct { int length; unsigned short *buttons; void (*routine)(Task *, Task *); } Code;
extern Code hidden_codes[];
extern long ram_06082358;       /* the buttons that are held */
extern long ram_0608235C;       /* the buttons that were pressed just now */
void episode_select(Task *t);
void play_ending(Task *t);
void play_hard_ending(Task *t);

#pragma inline(play_sound)
void play_sound(int what)
{
    Sound *s = &sounds[last_sound++];

    s->what = what;
    s->side = 0;
    s->volume = 127;
    sounds[last_sound].what = -1;
}

/* which of the extra weapons is asked for by the button held; each language could have had its own */
int pick_held_extra_xyz(void)
{
    switch (language & 15) {
    default:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    if (ram_06082358 & 16384) return 1;
    else if (ram_06082358 & 8192) return 2;
    else if (ram_06082358 & 4096) return 3;
    return 0;
}

int pick_held_extra_abc(void)
{
    switch (language & 15) {
    default:
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    if (ram_06082358 & 4) return 1;
    if (ram_06082358 & 1) return 2;
    if (ram_06082358 & 2) return 3;
    return 0;
}

void code_episode_select(Task *t, Task *menu)
{
    play_sound(3);
    menu->routine = episode_select;
    menu->step = 0;
    t->routine = 0;
}

void code_invincible(void)
{
    play_sound(3);
    invincible = 1;
}

void code_normal_ending(Task *t, Task *u)
{
    if (invincible == 0) {
        play_sound(3);
        round = 1;
        t->parent->parent->routine = play_ending;
        t->parent->parent->step = 0;
        u->routine = 0;
        t->routine = 0;
    }
}

void code_hard_ending(Task *t, Task *u)
{
    if (invincible == 0) {
        play_sound(3);
        t->parent->parent->routine = play_hard_ending;
        t->parent->parent->step = 0;
        u->routine = 0;
        t->routine = 0;
    }
}

void code_wizard_mode(void)
{
    play_sound(3);
    frames_per_picture = 2;
}

void code_episode_0(Task *t, Task *u)
{
    play_sound(3);
    round = 0;
    ram_06084BA8 = 0;
    *(long *)&t->parent->parent->data[4] = 0;
    u->routine = 0;
    t->routine = 0;
}

void code_rolling_mode(void)
{
    play_sound(3);
    rolling_mode = 1;
}

void code_unlock_extras(void)
{
    play_sound(3);
    dragon_only_open = extra_weapons_xyz = extra_weapons_abc = logo_a = logo_b = 1;
}

void code_dragon_only(void)
{
    if (dragon_only_open) {
        play_sound(3);
        dragon_only = 1;
    }
}

void code_rider_only_german(void)
{
    if ((language & 15) == 1) {
        play_sound(3);
        rider_only = 1;
    }
}

void code_rider_only_french(void)
{
    if ((language & 15) == 2) {
        play_sound(3);
        rider_only = 1;
    }
}

void code_rider_only_spanish(void)
{
    if ((language & 15) == 3) {
        play_sound(3);
        rider_only = 1;
    }
}

void code_rider_only_italian(void)
{
    if ((language & 15) == 4) {
        play_sound(3);
        rider_only = 1;
    }
}

typedef struct {                /* a task, with this for its data */
    char task[20];
    long next;                  /* the place for the next one */
    unsigned short pressed[16];
} Watcher;

/* the task that watches for them: keeps the last 16 presses, and looks whether they end in a code */
void check_hidden_codes(Task *t)
{
        Code *c;
    unsigned short *b;
    unsigned long buttons;
    int i, n;

    switch (t->step) {
    case 0:
        i = 16;
        b = ((Watcher *)t)->pressed;
        do {
            *b++ = 0;
        } while (--i);
        ((Watcher *)t)->next = 0;
        t->step++;
        break;
    case 1:
        if ((buttons = ram_0608235C) != 0) {
            i = ((Watcher *)t)->next;
            ((Watcher *)t)->pressed[i] = buttons;
            i++;
            i &= 15;
            ((Watcher *)t)->next = i;
            for (c = hidden_codes; (n = c->length) != 0; c++) {
                int k = i - n;

                k &= 15;
                b = c->buttons;
                do {
                    if (((Watcher *)t)->pressed[k] != *b++) break;
                    k++;
                    k &= 15;
                } while (--n);
                if (n == 0) {
                    c->routine(t, t->parent);
                    break;
                }
            }
        }
        break;
    }
}

/* 0602EFF8: which episode to begin with; left and right, or up and down, go through them */
typedef struct { char *name; char x, y, unknown_06[2]; } Choice;
typedef struct { void (*routine)(); long unknown_04[2]; char unknown_0c, step, unknown_0e[2]; Task *parent; long unknown_14[2]; unsigned long now; } Menu;
typedef struct { long unknown_00[6]; long unknown_18; } Watched;
extern Choice episode_menu[7];
extern long text_x, text_y;
extern unsigned short text_base;
extern long ram_06082364;       /* the buttons that are pressed, or held so long that they repeat */
extern char ram_0604878C[], ram_0604879C[], ram_060487A0[];
void clear_text(void);
int print_line(char *s);

void episode_select(Task *task)
{
    Menu *t = (Menu *)task;
    Choice *c;
    int n;

    switch (t->step) {
    case 0:
        clear_text();
        text_base = 0xe000;
        text_x = 15;
        text_y = 17;
        print_line(ram_0604878C);
        text_base = 0xf000;
        c = episode_menu;
        n = 7;
        do {
            text_x = c->x;
            text_y = c->y;
            print_line(c->name);
            c++;
        } while (--n);
        t->now = 0;
        text_x = episode_menu[0].x - 1;
        text_y = episode_menu[0].y;
        print_line(ram_0604879C);
        t->step++;
    case 1:
        if (ram_06082364 & 0x30) {
            c = &episode_menu[t->now];
            play_sound(9);
            text_base = 0xf000;
            text_x = c->x - 1;
            text_y = c->y;
            print_line(ram_060487A0);
            if (ram_06082364 & 0x10) {
                if ((long)--t->now < 0) t->now = 6;
            } else {
                if (++t->now >= 7) t->now = 0;
            }
            text_x = episode_menu[t->now].x - 1;
            text_y = episode_menu[t->now].y;
            print_line(ram_0604879C);
        }
        if (ram_0608235C & 0xe) {
            play_sound(0);
            round = t->now + 1;
            ((Watched *)t->parent)->unknown_18 = 0;
            t->routine = 0;
        }
        break;
    }
}
