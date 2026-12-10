static __inline__ int hgeglIs(int a, int b)
{
    return a == b;
}

int hgeglCaveatBefore(int a, int b)
{
    if (a == b)
        return 0;
    if (b == 0x3038)
        return 1;
    if (hgeglIs(b, 0x3050) & hgeglIs(a, 0x3038))
        return 0;
    return !hgeglIs(b, 0x3051);
}
