/* The routines of film.h: the black bars, the clock and the tracks. They are in the title's program and in all three demonstrations. */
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

void end_film_task(Task *t)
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

void fade_out_film(Task *t)
{
    fade_06028050(&ram_060825BC, NOW(ram_060825BC), 0xc210, 60);
    t->routine = 0;
}

void step_sound_track(SoundTrack *t)
{
    SoundEvent *e;

    switch (t->step) {
    case 0:
        t->event = film_sounds;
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
    t->length = film_length;
}

void add_tracks(Demo *t)
{
    Event *first;

    for (t->tracks = film_tracks; (first = t->tracks->first) != 0; t->tracks++) {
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
