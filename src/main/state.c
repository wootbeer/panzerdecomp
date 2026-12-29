/* 06011DBC: what something is doing, and what it is to do next. */

typedef struct {
    short flags;                        /* 00: 2: what it was doing is done */
    short wanted, now;                  /* 02 */
    short unknown_06[3];
    short time;                         /* 0C */
} State;

void change_state(State *s)
{
    if (s->now != s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
}

/* only to a higher one */
void raise_state(State *s)
{
    if (s->now < s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
}

#define IS_STATE_DONE(s) ((s)->flags & 2 ? 1 : 0)

void change_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) {
        s->now = s->wanted;
        s->wanted = 0;
    }
}

void raise_state_or_when_done(State *s)
{
    if (s->now < s->wanted) {
        s->now = s->wanted;
        s->wanted = 0;
        s->time = 0;
    }
    if (IS_STATE_DONE(s)) {
        s->now = s->wanted;
        s->wanted = 0;
    }
}

void next_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) s->now++;
}

void end_state_when_done(State *s)
{
    if (IS_STATE_DONE(s)) {
        s->now = 0;
        s->wanted = 0;
    }
}
