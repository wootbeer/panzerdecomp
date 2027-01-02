/* 0609116C: the words below the logo */
#include "task.h"
#include "drawing.h"
#include "plane.h"
extern short ram_06091298[];
extern long ram_06091264[];
extern void *ram_06091290[];
void init_registers(void);
void init_text(int n);
void set_display(long *options);
void set_maps(int plane, char *a, char *b, char *c, char *d);

void show_0609116C(void)
{
    short all;

    init_registers();
    copy_later(ram_06091298, (void *)0x25f00800, 16);
    registers->cycle_a0 = 0x37ffffff, changed = 1;
    (&registers->cycle_a0)[1] = 0x4ffffff, changed = 1;
    init_text(3);
    set_display(ram_06091264);
    unpack_0601DEB4(0x269737, (void *)0x25e20000);
    unpack_small_pages(ram_06091290, (char *)0x25e24000);
    set_maps(0, (char *)0x25e24000, (char *)0x25e24000, (char *)0x25e24000, (char *)0x25e24000);
    registers->planes_f8 = 4;
    registers->planes_fa = 0x700;
    registers->planes_fc = 0, changed = 1;
    all = 0x505;
    registers->order_f0 = all;
    registers->order_f2 = all;
    registers->order_f4 = all;
    registers->order_f6 = all, changed = 1;
}
