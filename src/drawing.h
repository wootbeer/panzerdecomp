/* What is drawn: the commands for VDP1, and the entries they are sorted by. */

typedef struct {
    unsigned short control, link, mode, colour, address, size;
    short xa, ya, xb, yb, xc, yc, xd, yd;
    unsigned short shading, unknown_1e;
} Command;                              /* as VDP1 has them */

typedef struct Entry {
    struct Entry *next;                 /* the nearer one, once sorted */
    short depth;
    unsigned short first, last;         /* the commands it stands for */
    short unknown_0a;
} Entry;

typedef struct { unsigned short corner[4]; } Shades;

typedef struct {
    Command *command;                   /* 00: the next */
    long unknown_04[2];
    short commands;                     /* 0C: how many */
    unsigned short last;                /* 0E: the number of the last */
    Shades *shades;                     /* 10: the last taken; they go downwards */
    long unknown_14[2];
    short count;                        /* 1C: of entries */
    short unknown_1e;
    Entry *next;                        /* 20 */
    Entry entries[1024];
} Drawn;                                /* by one processor */

typedef struct { unsigned short size, address; } Picture;

#define COMMANDS 0x25c00000
#define COMMAND(n) ((Command *)(COMMANDS + (n) * 8))  /* VDP1 counts them in eights */

extern Drawn drawn, second_drawn;
extern Picture *pictures;
