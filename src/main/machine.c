/* 0601E654: the interrupts, and what is loaded once */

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

void load_file(char *name, void *to);
int copy_later(void *from, void *to, int n);

void init_interrupts(void)
{
    Routine *p, r;
    int i;

    SET_CLOCK(1);
    p = ram_06048B08;
    for (i = 0; i < 64; i++) {
        r = *p++;
        if (r == 0) continue;
        SET_ROUTINE(i, r);
    }
    for (; i < 112; i++) {
        r = *p++;
        if (r == 0) continue;
        SET_SCU_ROUTINE(i, r);
    }
    SET_SCU_MASK(0xbffc);
    SET_SCU_ORDER(ram_06045BC4);
}

void init_loader(void)
{
    Loader *l = &ram_06081D84;

    l->busy = 0;
    l->loading = 0;
    l->unknown_08 = 0;
    l->unknown_0c = 1;
    l->unknown_10 = 0;
    l->unknown_14 = 0;
    l->unknown_18 = 0;
    l->unknown_1c = 3;
    l->unknown_20 = 0;
}

void load_pictures(void)
{
    load_file(ram_06045C44, (void *)0x25c28740);
    pictures = (Picture *)0x26c66c;
    copy_later((void *)0x234188, (void *)0x25f00000, 16);
}
