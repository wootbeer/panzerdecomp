/* 0601E04C: the files on the disc: what is being read, and a queue of what is to be read. */

typedef struct {
    char *name;
    void *to;
    void *file;                         /* once it is open */
} Request;
typedef struct {
    char state;                         /* 00: 1: reading; 2: reading the queue; 3: music plays; 4: music stands still; 5: sound from a file */
    char track, still;                  /* 01: of the music that is to start; it is to stop */
    char last, first, done;             /* 03: of the queue: put in, opened, read */
    char volume;                        /* 06 */
    long at_once;                       /* 08: sectors */
    Request queue[8];                   /* 0C */
} Files;
typedef struct {
    long type;                          /* 1: with the files' names */
    long count;
    void *entries;
} Directory;
#define FAIL() ((*(void (**)(void))0x0600026c)())
extern Files files;
extern Directory directory;
extern char directory_entries[];
extern long file_work[];
extern long ram_06086D88;
int GFS_Init(int open, void *work, Directory *d);
int GFS_NameToId(char *name);
void *GFS_Open(int id);
void GFS_SetTmode(void *f, int mode);
void GFS_GetFileSize(void *f, long *size, long *count, long *last);
long GFS_Fread(void *f, long count, void *to, long size);
void GFS_Close(void *f);
void PCM_Init(void);
void PCM_VblIn(void);
void GFS_SetTransPara(void *f, int count);
int GFS_NwFread(void *f, long count, void *to, long size);
int GFS_NwExecServer(void *status);
int GFS_NwIsComplete(void *f);
void init_files(void);
/* for the CD player: where on the disc, and from where to where it plays */
typedef struct { long type; char track; unsigned char index; } Place;
typedef struct { Place from, to; unsigned char mode; } Play;
typedef struct { char c[8]; long unknown_08[2]; } Order;
extern char ram_06045BB0[];             /* how often each track is played */
int ram_06033208(Play *p);
int ram_060332C6(Place *p);
void add_command(Order *o);

#include "machine.h"
typedef void (*Routine)();
/* the machine's own routines, called through its table */
#define SYSTEM(n) (*(Routine *)(0x06000000 + (n)))
#define TO_CD_PLAYER SYSTEM(0x26c)
void step_files(void);
void ram_06032E9A(unsigned char *status);
void init_files_too(void);
void load_file(char *name, void *to);

void init_files_too(void)
{
    files.volume = 6;
    init_files();
}

void init_files(void)
{
    Files *f = &files;
    Request *r;
    int n;

    ram_06086D88 = 0x24020000;
    (&directory)->type = 1;
    (&directory)->count = 100;
    (&directory)->entries = directory_entries;
    GFS_Init(8, file_work, &directory);
    PCM_Init();
    f->state = 0;
    f->track = 0;
    f->still = 0;
    f->last = 0;
    f->first = 0;
    f->done = 0;
    f->at_once = 1;
    r = f->queue;
    n = 8;
    while (n--) {
        r->file = 0;
        r++;
    }
}

void load_file(char *name, void *to)
{
    long size, count, last, all;
    int id;
    void *f;
    char before;
    Files *q = &files;

    if (q->state == 2) before = 2;
    else before = 0;
    q->state = 1;
    if ((id = GFS_NameToId(name)) < 0) FAIL();
    if ((f = GFS_Open(id)) == 0) FAIL();
    GFS_SetTmode(f, 1);
    GFS_GetFileSize(f, &size, &count, &last);
    all = (count - 1) * size + last;
    if (GFS_Fread(f, count, to, all) != all) FAIL();
    GFS_Close(f);
    q->state = before;
}

int queue_file(char *name, void *to)
{
    Files *f = &files;
    Request *r;
    int next = f->last;

    next++;
    next &= 7;
    if (next != f->first) {
        r = &f->queue[(char)next];
        r->name = name;
        r->to = to;
        f->last = next;
        return 1;
    }
    return 0;
}

/* 0601E1E0: a step of all that has to do with the disc */
void step_files(void)
{
    long size, count, rest;
    long status;
    int id;
    void *g;
    Request *r;
    Files *f = &files;
    int last, opened, done;

    if (f->state == 1) return;
    last = f->last;
    opened = f->first;
    done = f->done;
    if (last != opened) {
        f->state = 2;
        do {
            opened++;
            opened &= 7;
            r = &f->queue[(char)opened];
            if ((id = GFS_NameToId(r->name)) < 0) FAIL();
            if ((g = GFS_Open(id)) == 0) FAIL();
            r->file = g;
            GFS_SetTmode(g, 3);
            GFS_SetTransPara(g, f->at_once);
            GFS_GetFileSize(g, &size, &count, &rest);
            if (GFS_NwFread(g, count, r->to, (count - 1) * size + rest) < 0) FAIL();
        } while (last != opened);
        f->first = opened;
    }
    if (f->state == 2) {
        if (GFS_NwExecServer(&status) == 3) FAIL();
        if (opened != done) {
            do {
                done++;
                done &= 7;
                r = &f->queue[(char)done];
                g = r->file;
                if (!GFS_NwIsComplete(g)) return;
                GFS_Close(g);
                r->file = 0;
                f->done = done;
            } while (opened != done);
        } else {
            f->state = 0;
        }
    } else if (f->state == 5) {
        PCM_VblIn();
    } else if (f->still) {
        if (f->state == 3) {
            Place at;

            f->state = 4;
            (&at)->type = 3;
            ram_060332C6(&at);
        }
    } else if (f->track && (f->state == 0 || f->state == 3)) {
        Play p;
        Order o;

        f->state = 3;
        (&p)->from.type = (&p)->to.type = 2;
        (&p)->from.track = (&p)->to.track = f->track;
        (&p)->from.index = (&p)->to.index = 0;
        (&p)->mode = ram_06045BB0[f->track];
        ram_06033208(&p);
        o.c[0] = -128;
        o.c[2] = f->volume << 5;
        o.c[3] = f->volume << 5;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        o.c[0] = -127;
        o.c[2] = 31;
        o.c[3] = 15;
        o.c[4] = 0;
        o.c[5] = 0;
        o.c[6] = 0;
        o.c[7] = 0;
        add_command(&o);
        f->track = 0;
    } else if (f->state == 4) {
        Play p;

        f->state = 3;
        (&p)->from.type = (&p)->to.type = 3;
        (&p)->mode = 255;
        ram_06033208(&p);
    }
}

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
