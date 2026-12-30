/* 0602BD18: how the game starts out: every hidden setting off, and the files that stay loaded */
typedef struct { char c[6]; } Six;

extern char ram_0600202A[], ram_06084C10[];
extern long difficulty, invincible, frames_per_picture, ram_06084BC4, rider_only, rolling_mode, logo_a, logo_b;
extern long extra_weapons_abc, extra_weapons_xyz, dragon_only_open;
extern short dragon_only;
extern char ram_06047F18[], ram_06047F24[], ram_06047F30[];
void load_file(char *name, void *to);

void init_game_settings(void)
{
    char *from = ram_0600202A, *to = ram_06084C10;

    *to = *from++;
    to++;
    *to = *from++;
    to++;
    *to = *from++;
    to++;
    *to = *from++;
    to++;
    *to = *from++;
    to++;
    *to = *from++;
    to++;
    *to = 0;
    difficulty = 1;
    invincible = 0;
    frames_per_picture = 3;
    ram_06084BC4 = 0;
    dragon_only = 0;
    rider_only = 0;
    rolling_mode = 0;
    logo_b = 0;
    logo_a = 0;
    extra_weapons_abc = 0;
    extra_weapons_xyz = 0;
    dragon_only_open = 0;
    load_file(ram_06047F18, (void *)0x200000);
    load_file(ram_06047F24, (void *)0x25a0a000);
    load_file(ram_06047F30, (void *)0x25c10000);
}
