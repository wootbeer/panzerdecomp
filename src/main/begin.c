/* 0602FF8C: VDP1 and the lists of what is drawn, at the start. */

#include "drawing.h"

typedef struct { char unknown_00[0xf0]; short priority[4]; } Registers;

extern Registers *registers;
extern char changed;
extern short ram_06086D78;
extern char ram_06086D7A;
extern long ram_06086D7C;
extern unsigned short *first_link;
extern unsigned short last_link;

void init_drawing(void)
{
    Drawn *d = &drawn, *other = &d[1];
    volatile unsigned short *r;
    Command *c;

    ram_06086D78 = 0;
    r = (volatile unsigned short *)0x25d00004;
    *r++ = 2;
    *r++ = 0;
    *r++ = 0;
    *r = 0x58e0;
    ram_06086D7C = 1;
    ram_06086D7A = 0;
    registers->priority[0] = 0x606;
    registers->priority[1] = 0x606;
    registers->priority[2] = 0x606;
    registers->priority[3] = 0x606;
    changed = 1;
    c = (Command *)COMMANDS;
    c->control = 9;
    c->xc = 352;
    c->yc = 224;
    c++;
    c->control = 10;
    c->xa = 176;
    c->ya = 111;
    c++;
    first_link = &c->link;
    c->control = 0x1004;
    c->mode = 0xc0;
    c->colour = 0;
    c->xa = -176;
    c->ya = 73;
    c->xb = 175;
    c->yb = 73;
    c->xc = 175;
    c->yc = 112;
    c->xd = -176;
    c->yd = 112;
    c++;
    last_link = ((long)c - COMMANDS) >> 3;
    c->control = 0x8000;
    c++;
    *first_link = last_link;
    d->unknown_04[0] = (long)c;
    d->unknown_04[1] = 0x25c08000;
    other->unknown_04[0] = 0x25c04000;
    other->unknown_04[1] = 0x25c0c000;
    d->command = (Command *)d->unknown_04[0];
    *(unsigned short *)&d->commands = 0;
    other->command = (Command *)other->unknown_04[0];
    *(unsigned short *)&other->commands = 0;
    d->unknown_14[0] = 0x25c80000;
    d->shades = (Shades *)d->unknown_14[0];
    d->unknown_14[1] = 0x25c7e000;
    other->unknown_14[0] = 0x25c7f000;
    other->shades = (Shades *)other->unknown_14[0];
    other->unknown_14[1] = 0x25c7d000;
    d->next = d->entries;
    *(unsigned short *)&d->count = 0;
    other->next = other->entries;
    *(unsigned short *)&other->count = 0;
}
