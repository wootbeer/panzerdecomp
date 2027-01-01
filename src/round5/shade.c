/* 0609C96A: a shade by how far away something small is */

long shade_0609C96A(long depth)
{
    if (depth < 0x3200) return 0xc210;
    else if (depth < 0x4b00) return 0xc631;
    else if (depth < 0x6400) return 0xca52;
    else if (depth < 0x7d00) return 0xce73;
    else if (depth < 0x9600) return 0xd294;
    else if (depth < 0xaf00) return 0xd6b5;
    else if (depth < 0xc800) return 0xdad6;
    else if (depth < 0xe100) return 0xdef7;
    else if (depth < 0xfa00) return 0xe318;
    else if (depth < 0x11300) return 0xe739;
    else return 0xeb5a;
}
