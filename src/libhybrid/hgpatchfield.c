extern unsigned hgGetLE32(const unsigned char *p);
extern void hgPutLE32(unsigned char *p, unsigned v);
extern unsigned hgPutBits(unsigned w, int pos, int n, unsigned v);
extern const unsigned char hgFieldBits[] __asm__("d_0004a790") __attribute__((visibility("hidden")));

void hgPatchField(int op, int off, unsigned char *base, int unused, int *tab, int v)
{
    unsigned char *p = base + (off + tab[0]);
    int pos, n;
    unsigned w;

    if (op == 52) {
        pos = tab[1];
        n = tab[2];
    } else {
        pos = hgFieldBits[op * 2];
        n = hgFieldBits[op * 2 + 1];
    }
    w = hgGetLE32(p);
    switch (op) {
    case 52:
    case 55:
        break;
    case 53: {
        int u = v;
        int r = 0;

        while ((u & 0xffffff00) != 0) {
            r++;
            u = u << 2 | (unsigned)u >> 30;
        }
        v = u | r << 8;
        break;
    }
    case 54:
    case 56: {
        int up = 1;

        if (v < 0) {
            v = -v;
            up = 0;
        }
        w = hgPutBits(w, 23, 1, up);
        if (op == 56)
            w = hgPutBits(w, 8, 4, (unsigned)v >> 4);
        break;
    }
    }
    w = hgPutBits(w, pos, n, v);
    hgPutLE32(p, w);
}
