/* 0601E04C: the files on the disc: what is being read, and a queue of what is to be read. */

typedef struct {
    char *name;
    void *to;
    long unknown_08;
} Request;

typedef struct {
    char state;                         /* 00: 1: reading */
    char unknown_01, unknown_02;
    char last, first;                   /* 03: of the queue */
    char unknown_05, unknown_06;
    long unknown_08;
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
void init_files(void);

void init_files_too(void)
{
    files.unknown_06 = 6;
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
    f->unknown_01 = 0;
    f->unknown_02 = 0;
    f->last = 0;
    f->first = 0;
    f->unknown_05 = 0;
    f->unknown_08 = 1;
    r = f->queue;
    n = 8;
    while (n--) {
        r->unknown_08 = 0;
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
