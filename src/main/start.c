/* 0601E4B6: starting the machine: what interrupts call, the display, the files, the controllers. */

typedef void (*Routine)();

/* the machine's own routines, called through its table */
#define SYSTEM(n) (*(Routine *)(0x06000000 + (n)))
#define SET_SCU_ROUTINE SYSTEM(0x300)
#define SET_ROUTINE SYSTEM(0x310)
#define SET_CLOCK SYSTEM(0x320)
#define SET_SCU_MASK SYSTEM(0x340)
#define SET_SCU_ORDER SYSTEM(0x280)
#define TO_CD_PLAYER SYSTEM(0x26c)

typedef struct {
    long busy, loading, unknown_08, unknown_0c, unknown_10, unknown_14, unknown_18, unknown_1c, unknown_20;
} Loader;

extern Routine ram_06048B08[];
extern long ram_06045BC4[];
extern struct { long a, b, c; } ram_06082940;
extern Loader ram_06081D84;
extern char ram_06045C44[];
typedef struct { unsigned short size, address; } Picture;
extern Picture *pictures;

void ram_06032E9A(unsigned char *status);
void clear_divider(void);
void init_interrupts(void);
void init_display(void);
void init_files_too(void);
void init_input(void);
void ram_0602F3AC(void);
void init_game_settings(void);
void load_file(char *name, void *to);
int copy_later(void *from, void *to, int n);

/* 0601E4B6 */
void end_if_open(void)
{
    struct { unsigned char state, rest[11]; } status;

    ram_06032E9A(&status);
    if ((&status)->state == 38) TO_CD_PLAYER();
}

void to_cd_player(void)
{
    TO_CD_PLAYER();
}

void init_all(void)
{
    clear_divider();
    init_interrupts();
    init_display();
    init_files_too();
    init_input();
    ram_0602F3AC();
    init_game_settings();
    {
        long *p = (long *)&ram_06082940;

        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
    }
}
