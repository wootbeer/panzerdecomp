/* 0602E9D8: the files that a program needs. */

typedef struct { long how; char *name; void *to; } Wanted;
extern Wanted *program_files[];
void load_file(char *name, void *to);
int queue_file(char *name, void *to);
void add_command(void *c);

/* what a program needs, by its list */
void load_program_files(int program)
{
    Wanted *w = program_files[program];
    struct { char what, unknown_01, f2, f3, f4, f5, f6, f7; long rest[2]; } c;

    c.what = 12;
    c.f2 = 0;
    c.f3 = 0;
    c.f4 = 0;
    c.f5 = 0;
    c.f6 = 0;
    c.f7 = 0;
    add_command(&c);
    c.what = 13;
    c.f2 = 0;
    c.f3 = 0;
    c.f4 = 0;
    c.f5 = 0;
    c.f6 = 0;
    c.f7 = 0;
    add_command(&c);
    while (1) {
        switch (w->how) {
        case 0:
            return;
        case 1:
            load_file(w->name, w->to);
            break;
        case 2:
            queue_file(w->name, w->to);
            break;
        }
        w++;
    }
}
