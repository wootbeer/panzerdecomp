/* 0602728C: text on a scroll plane, from the game's own letters. */

#define MAP ((unsigned short *)0x25e06000)              /* 64 letters in a line */
#define TEXT_OFF ((char *)((long)&text_off | 0x20000000))       /* both processors look at it */

typedef struct {
    long unknown_00;
    long blanks;                        /* 04: what's in front of a number: blanks, not zeros */
    long width;                         /* 08 */
    char *to;                           /* 0C */
    long count;                         /* 10 */
} Format;

extern long text_x, text_y;
extern unsigned short text_base;        /* the number of the first letter */
extern char text_off;
extern char ram_06046406[], ram_06046417[];
extern long ram_060462B4[], ram_060463B4[];

void show_06029D8A(void *a);
void show_0602A072(void *a);
void unpack_0601DEB4(void *from, void *to);
void set_maps_0602A438(int plane, void *a, void *b, void *c, void *d);
void copy_later(void *from, void *to, int n);

void init_text(int plane)
{
    char *p;

    if (plane == 2) show_06029D8A(ram_060463B4);
    else if (plane == 3) show_0602A072(ram_060463B4);
    unpack_0601DEB4((void *)0x237f44, (void *)0x25e00000);
    set_maps_0602A438(plane, MAP, MAP, MAP, MAP);
    copy_later(ram_060462B4, (void *)0x25f00b00, 128);
    p = TEXT_OFF;
    *p = 0;
}

void clear_text(void)
{
    long *p = (long *)MAP;
    int n = 512;

    do {
        *p = 0;
        p++;
        *p = 0;
        p++;
        *p++ = 0;
        *p++ = 0;
    } while (--n);
}

int print_line(char *s)
{
    int n = print(s);

    text_x = 0;
    if (++text_y > 63) text_y = 0;
    return n;
}

int print_high_line(char *s)
{
    int n = print_high(s);

    text_x = 0;
    if ((text_y += 2) > 63) text_y = 0;
    return n;
}

int print(char *s)
{
    int n = 0;
    unsigned short *to = MAP + (text_y * 64 + text_x);
    unsigned short base = text_base;
    char c;

    if (!*TEXT_OFF) {
        while ((c = *s++) != 0) {
            if (c >= 32 && c <= 127) {
                *to++ = (unsigned short)(c - 32) + base;
                n++;
            }
        }
    }
    return n;
}

/* letters of two rows */
int print_high(char *s)
{
    int n = 0;
    unsigned short *to = MAP + (text_y * 64 + text_x);
    unsigned short *below = MAP + ((text_y + 1) * 64 + text_x);
    unsigned short base = text_base + 96;
    unsigned short letter;
    char c;

    if (!*TEXT_OFF) {
        while ((c = *s++) != 0) {
            if (c >= 32 && c <= 127) {
                letter = (c - 32) / 8 * 16 + (c - 32 & 7);
                *to++ = (unsigned short)(letter + 1) + base;
                *below++ = (unsigned short)(letter + 9) + base;
                n++;
            }
        }
    }
    return n;
}

/* 06027C40: a number by its digits of 10 */
void put_number(unsigned long v, int is_signed, Format *f)
{
    char sign = ' ';
    char text[16];
    char *p;
    int n = 0;
    char blank;
    char c;

    if (is_signed && (v & 0x80000000)) {
        v = ~v + 1;
        sign = '-';
    }
    blank = f->blanks == 0 ? '0' : ' ';
    p = &text[14];
    *p-- = 0;
    if (v) {
        while (v) {
            *p-- = '0' + (char)(v % 10);
            v /= 10;
            n++;
        }
        if (sign == '-') {
            *f->to++ = sign;
            f->count++;
        }
        if ((f->width -= n) > 0) {
            while (f->width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        while ((c = *++p) != 0) {
            *f->to++ = c;
            f->count++;
        }
    } else {
        if (--f->width > 0) {
            while (f->width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        *f->to++ = '0';
        f->count++;
    }
}

/* 06027D5E: a number by its digits of 16, small letters or large */
void put_hex(unsigned long v, int large, Format *f)
{
    char *digits;
    char text[16];
    char *p;
    int n = 0;
    char blank;
    char c;

    if (large) digits = ram_06046406;
    else digits = ram_06046417;
    blank = f->blanks == 0 ? '0' : ' ';
    p = &text[14];
    *p-- = 0;
    if (v) {
        while (v) {
            *p-- = digits[v & 15];
            v >>= 4;
            n++;
        }
        if ((f->width -= n) > 0) {
            while (f->width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        while ((c = *++p) != 0) {
            *f->to++ = c;
            f->count++;
        }
    } else {
        if (--f->width > 0) {
            while (f->width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        *f->to++ = '0';
        f->count++;
    }
}

void clear_format(Format *f)
{
    f->unknown_00 = 0;
    f->blanks = 1;
    f->width = 0;
}

void put_formatted(char *s, Format *f)
{
    char c;
    char *p;
    int n = 0;
    char blank;

    if (f->width) {
        blank = f->blanks == 0 ? '0' : ' ';
        p = s;
        while (*p++ != 0) n++;
        if ((f->width -= n) > 0) {
            while (f->width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
    }
    while ((c = *s++) != 0) {
        *f->to++ = c;
        f->count++;
    }
}

void stop_text(void)
{
    char *p;

    p = TEXT_OFF;
    *p = 1;
}

void allow_text(void)
{
    char *p;

    p = TEXT_OFF;
    *p = 0;
}
