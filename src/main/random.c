/* 06025D20: numbers in no order anyone would notice. */
typedef union {
    unsigned long all;
    struct { unsigned short high, low; } half;
} Halves;

extern unsigned long random_seed;

unsigned long random_number(void)
{
    Halves a, b;

    a.all = random_seed;
    if (a.half.low == 0) a.all ^= 0x2a6d365b;
    b.all = a.all;
    a.all <<= 2;
    a.all += b.all;
    a.all <<= 3;
    a.all += b.all;
    b.all = a.all & 0xffff;
    a.all = a.all << 16 | a.all >> 16;
    b.half.low += a.half.low;
    a.half.low = b.half.low;
    a.all = a.all << 16 | a.all >> 16;
    random_seed = a.all;
    return b.all;
}
