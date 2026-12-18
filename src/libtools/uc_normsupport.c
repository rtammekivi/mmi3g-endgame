typedef struct UdProp {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned char flags;
    unsigned char f7;
    unsigned int f8;
    unsigned int f12;
} UdProp;

typedef struct UdTab {
    void *f0;
    void *f4;
    unsigned short *idx;
} UdTab;

extern const UdProp ud_props[] __asm__("s_0003eb70") __attribute__((visibility("hidden")));

int UC_NORMSUPPORT_LNOC(UdTab *h, int c)
{
    unsigned char f = ud_props[h->idx[c]].flags;

    if (f & 2)
        return 1;
    if (!(f & 1))
        return 2;
    if (f & 4)
        return 3;
    return 0;
}
