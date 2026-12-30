/* 0602728C: text on a scroll plane, from the game's own letters. */

#define MAP ((unsigned short *)0x25e06000)              /* 64 letters in a line */
#define TEXT_OFF ((char *)((long)&text_off | 0x20000000))       /* both processors look at it */

typedef struct {
    long unknown_00;
    long blanks;                        /* 04: what's in front of a number: blanks, not zeros */
    long width;                         /* 08 */
} Width;
typedef struct {
    Width w;
    char *to;                           /* 0C */
    long count;                         /* 10 */
} Format;

extern long text_x, text_y;
extern unsigned short text_base;        /* the number of the first letter */
extern char text_off;
extern char ram_06046406[], ram_06046417[];
extern char ram_060463E8[], ram_060463F7[];  /* what is printed in place of what is wrong */
extern long ram_060462B4[], ram_060463B4[];

void set_display_2(long *options);
void set_display_3(long *options);
void unpack_0601DEB4(void *from, void *to);
void set_maps(int plane, void *a, void *b, void *c, void *d);
void copy_later(void *from, void *to, int n);
void put_number(unsigned long v, int is_signed, Format *f);
void put_hex(unsigned long v, int large, Format *f);
void put_formatted(char *s, Format *f);
#pragma inline(clear_format)
#define PUT(f, c) { *(f)->to++ = c; (f)->count++; }

/* the arguments after the first, each at an address that 4 divides */
#define ARGS_START(a, first) \
    (a) = (long)((char *)&(first) + 4) & 3 ? (char *)&(first) + 8 : (char *)&(first) + 4
#define NEXT_ARG(a) \
    ((a) = (long)((a) + 4) & 3 ? (a) + 8 : (a) + 4, *(long *)((long)((a) - 4) & 3 ? (a) - 8 : (a) - 4))

void init_text(int plane)
{
    char *p;

    if (plane == 2) set_display_2(ram_060463B4);
    else if (plane == 3) set_display_3(ram_060463B4);
    unpack_0601DEB4((void *)0x237f44, (void *)0x25e00000);
    set_maps(plane, MAP, MAP, MAP, MAP);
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

void clear_format(Width *w)
{
    w->unknown_00 = 0;
    w->blanks = 1;
    w->width = 0;
}

/* 060274F4: %c, %d, %u, %x, %X and %s, with a width of up to two digits; a 0 in front of it: zeros, not blanks */
int print_060274F4(char *s, ...)
{
    Format f;
    char digits[4];
    char text[256];
    long start;
    char *args;
    char c;
    int n;

    ARGS_START(args, s);
    (&f)->to = text;
    *text = 0;
    clear_format(&f.w);
    f.count = start = 0;
    while ((c = *s++) != 0) {
        if (c == '%') {
            switch (*s++) {
            case '%':
                PUT(&f, '%')
                continue;
            case '0':
                f.w.blanks = 0;
                break;
            default:
                s--;
                break;
            }
            c = *s++;
            n = 0;
            while (c >= '0' && c <= '9') {
                digits[n++] = c;
                c = *s++;
            }
            switch (n) {
            case 0:
                f.w.width = 0;
                break;
            case 1:
                f.w.width = digits[0] - '0';
                break;
            case 2:
                f.w.width = (digits[0] - '0') * 10 + digits[1] - '0';
                break;
            default:
                print_line(ram_060463E8);
                return 0;
            }
            switch (c) {
            case 'c':
                {
                    long v = NEXT_ARG(args);

                    PUT(&f, v & 127)
                }
                break;
            case 'd':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_number(v, 1, &f);
                }
                break;
            case 'u':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_number(v, 0, &f);
                }
                break;
            case 'x':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_hex(v, 0, &f);
                }
                break;
            case 'X':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_hex(v, 1, &f);
                }
                break;
            case 's':
                {
                    char *v = (char *)NEXT_ARG(args);

                    put_formatted(v, &f);
                }
                break;
            default:
                print_line(ram_060463E8);
                return 0;
            }
            clear_format(&f.w);
        } else if (c == '\n') {
            *(&f)->to++ = 0;
            start = f.count;
            print_line(text);
            (&f)->to = text;
            *text = 0;
            clear_format(&f.w);
        } else {
            PUT(&f, c)
        }
    }
    *(&f)->to++ = 0;
    print(text);
    if ((text_x += f.count - start) > 63) {
        text_x -= 64;
        text_y++;
    }
    return f.count;
}

/* 0602788A: the same in letters of two rows; but after an end of line it goes down one row only, and prints that line small */
int print_high_0602788A(char *s, ...)
{
    Format f;
    char digits[4];
    char text[256];
    long start;
    char *args;
    char c;
    int n;

    ARGS_START(args, s);
    (&f)->to = text;
    *text = 0;
    clear_format(&f.w);
    f.count = start = 0;
    while ((c = *s++) != 0) {
        if (c == '%') {
            switch (*s++) {
            case '%':
                PUT(&f, '%')
                continue;
            case '0':
                f.w.blanks = 0;
                break;
            default:
                s--;
                break;
            }
            c = *s++;
            n = 0;
            while (c >= '0' && c <= '9') {
                digits[n++] = c;
                c = *s++;
            }
            switch (n) {
            case 0:
                f.w.width = 0;
                break;
            case 1:
                f.w.width = digits[0] - '0';
                break;
            case 2:
                f.w.width = (digits[0] - '0') * 10 + digits[1] - '0';
                break;
            default:
                print_line(ram_060463F7);
                return 0;
            }
            switch (c) {
            case 'c':
                {
                    long v = NEXT_ARG(args);

                    PUT(&f, v & 127)
                }
                break;
            case 'd':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_number(v, 1, &f);
                }
                break;
            case 'u':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_number(v, 0, &f);
                }
                break;
            case 'x':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_hex(v, 0, &f);
                }
                break;
            case 'X':
                {
                    unsigned long v = NEXT_ARG(args);

                    put_hex(v, 1, &f);
                }
                break;
            case 's':
                {
                    char *v = (char *)NEXT_ARG(args);

                    put_formatted(v, &f);
                }
                break;
            default:
                print_line(ram_060463F7);
                return 0;
            }
            clear_format(&f.w);
        } else if (c == '\n') {
            *(&f)->to++ = 0;
            start = f.count;
            print_line(text);
            (&f)->to = text;
            *text = 0;
            clear_format(&f.w);
        } else {
            PUT(&f, c)
        }
    }
    *(&f)->to++ = 0;
    print_high(text);
    if ((text_x += f.count - start) > 63) {
        text_x -= 64;
        text_y += 2;
    }
    return f.count;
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
    blank = f->w.blanks == 0 ? '0' : ' ';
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
        if ((f->w.width -= n) > 0) {
            while (f->w.width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        while ((c = *++p) != 0) {
            *f->to++ = c;
            f->count++;
        }
    } else {
        if (--f->w.width > 0) {
            while (f->w.width--) {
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
    blank = f->w.blanks == 0 ? '0' : ' ';
    p = &text[14];
    *p-- = 0;
    if (v) {
        while (v) {
            *p-- = digits[v & 15];
            v >>= 4;
            n++;
        }
        if ((f->w.width -= n) > 0) {
            while (f->w.width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        while ((c = *++p) != 0) {
            *f->to++ = c;
            f->count++;
        }
    } else {
        if (--f->w.width > 0) {
            while (f->w.width--) {
                *f->to++ = blank;
                f->count++;
            }
        }
        *f->to++ = '0';
        f->count++;
    }
}

void put_formatted(char *s, Format *f)
{
    char c;
    char *p;
    int n = 0;
    char blank;

    if (f->w.width) {
        blank = f->w.blanks == 0 ? '0' : ' ';
        p = s;
        while (*p++ != 0) n++;
        if ((f->w.width -= n) > 0) {
            while (f->w.width--) {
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
