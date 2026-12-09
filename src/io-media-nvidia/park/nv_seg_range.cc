/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gi_ent {
    unsigned char count;
    unsigned char flags;
    unsigned short base;
    int x4;
};

struct gi_tab {
    char pad0[20];
    unsigned short sel[32];
    gi_ent ent[99];
    unsigned short pos[1604];
    char padff4[0xffc - 0xff4];
    int cur;
    long data;

    int edge(int c, int *a, unsigned int *b) __asm__("FUN_081fdfc0");
    int range(unsigned int n, int *addr, int *len) __asm__("FUN_081fe660");

    bool valid(unsigned int n)
    {
        if (cur == 0 || n == 0 || n > ent[cur].count)
            { return false; }
        return true;
    }
};

int gi_tab::range(unsigned int n, int *addr, int *len)
{
    int c = cur;
    if (__builtin_expect(c == 0, 0))
        return 0x8000000a;
    if (n == 0 || n > ent[c].count)
        return 0x8000000a;
    unsigned int k = ent[c].base + n - 2;
    if (k > 0x643)
        { return 0x8000000a; }
    unsigned int a = pos[k + 4] & 0x3ff;
    unsigned int e;
    if (n < ent[c].count - 1u) {
        e = pos[k + 5] & 0x3ff;
    } else {
        int s;
        unsigned int t;
        edge(c, &s, &t);
        e = t;
    }
    *addr = data + (a << 11);
    *len = e - a;
    return 0;
}
