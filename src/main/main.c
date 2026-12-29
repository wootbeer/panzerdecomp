/* 0600424A: small parts of the start of the program, and playing sound straight from the disc */
typedef struct {
    long busy, loading;
    long unknown_08[6];
    long unknown_20;
} Loader;
typedef struct {
    void *file;                 /* of Sega's file system */
    void *pcm;                  /* of Sega's sound library */
    long samples;
} Stream;

extern Loader ram_06081D84;
extern struct { long over, unknown_04[4], unknown_14; } ram_0604CF20;
extern long ram_06081DA0;
extern char ram_06081D18;
extern long ram_0603E620[72], ram_0603E600[8];
extern char ram_06046EC0[], ram_06047E4B[];
void sub_0601DF50(void);
void sub_0601DEB4(void *from, void *to);
int PCM_GetPlayStatus(void *pcm);
void PCM_Task(void *pcm);
long sub_06034D18(void *pcm);
int sub_06035014(void *pcm);
void sub_06035074(void *pcm);
void sub_060353D6(void *pcm);
void GFS_Close(void *file);
long GFS_NameToId(char *name);
void *GFS_Open(long id);
void sub_0601E4DA(int what);

void wait_for_loader(void)
{
    ram_06081D84.busy = 1;
    while (ram_06081D84.busy) sub_0601DF50();
    while (ram_06081D84.loading) sub_0601DF50();
    ram_06081D84.unknown_20 = 0;
}

/* the display as it is before the title */
void init_display(void)
{
    long *to, *from;
    int n;

    n = 72;
    from = ram_0603E620;
    to = (long *)0x25f80000;
    do {
        *to++ = *from++;
    } while (--n);
    n = 8;
    from = ram_0603E600;
    to = (long *)0x25f00000;
    do {
        *to++ = *from++;
    } while (--n);
    sub_0601DEB4(ram_06046EC0, (void *)0x25e40000);
    sub_0601DEB4(ram_06047E4B, (void *)0x25e60000);
    *(long *)0x25f80018 = 0x04ffffff;
    *(long *)0x25f80000 = 0x80010000;
}

void reset_06004CA4(void)
{
    long *p = &ram_0604CF20.over;

    p[0] = 0;
    p[5] = 0;
}

int play_stream(Stream *s)
{
    void *pcm = s->pcm;

    if (PCM_GetPlayStatus(pcm) != 5) {
        PCM_Task(pcm);
        s->samples = sub_06034D18(pcm);
        if (sub_06035014(pcm) == 1) {
            ram_0604CF20.over = 1;
            sub_06035074(pcm);
        }
        return 1;
    }
    return 0;
}

void close_stream(Stream *s)
{
    ram_06081DA0 = 3;
    ram_06081D18 = 0;
    sub_060353D6(s->pcm);
    GFS_Close(s->file);
    s->file = 0;
}

void *open_file(char *name)
{
    long id;
    void *file;

    if ((id = GFS_NameToId(name)) < 0) sub_0601E4DA(0);
    if ((file = GFS_Open(id)) == 0) sub_0601E4DA(1);
    return file;
}
