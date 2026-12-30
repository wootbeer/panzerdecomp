/* The nearest of four directions, and each turned: 1000h is the full circle. */
short direction(short a)
{
    a = (a - 0x200) & 0xfff;
    if (a < 0x400) return 0;
    if (a < 0x800) return 0x400;
    if (a < 0xc00) return 0x800;
    return 0xc00;
}

short direction_right(short a)
{
    a = (a + 0x200) & 0xfff;
    if (a < 0x400) return 0x400;
    if (a < 0x800) return 0x800;
    if (a < 0xc00) return 0xc00;
    return 0;
}

short direction_left(short a)
{
    a = (a - 0x200) & 0xfff;
    if (a < 0x400) return 0xc00;
    if (a < 0x800) return 0;
    else if (a < 0xc00) return 0x400;
    return 0x800;
}

short direction_behind(short a)
{
    a = (a + 0x200) & 0xfff;
    if (a < 0x400) return 0x800;
    if (a < 0x800) return 0xc00;
    else if (a < 0xc00) return 0;
    return 0x400;
}
