void vgiWordFill(int *p, int v, unsigned n)
{
    switch (n & 7) {
    default:
    case 7:
        p[6] = v;
    case 6:
        p[5] = v;
    case 5:
        p[4] = v;
    case 4:
        p[3] = v;
    case 3:
        p[2] = v;
    case 2:
        p[1] = v;
    case 1:
        p[0] = v;
    case 0:
        break;
    }
    p += n & 7;
    n = (int)n >> 3;
    while (n-- != 0) {
        p[7] = v; p[6] = v; p[5] = v; p[4] = v; p[3] = v; p[2] = v; p[1] = v; p[0] = v;
        p += 8;
    }
}
