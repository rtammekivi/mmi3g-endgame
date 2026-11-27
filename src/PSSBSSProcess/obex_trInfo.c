/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct obex_l2 {
    unsigned char flags;
    unsigned char state;
    char pad2[0xaa];
    unsigned char fac[4];
};

struct obex_trinfo {
    char pad0[2];
    unsigned char f2;
    char pad3;
    unsigned short mtu;
    unsigned short f6;
    void *f8;
    int f0c;
};

unsigned short obex_l2Mtu(void *l) __asm__("FUN_081f418c");
int obex_l2Peer(void *l) __asm__("FUN_081f430c");

int obex_trInfo(unsigned char *l, struct obex_trinfo *i) __asm__("FUN_081e6e44");

int obex_trInfo(unsigned char *l, struct obex_trinfo *i)
{
    struct obex_l2 *q;

    i->f2 = 4;
    i->f6 = 4;
    i->mtu = obex_l2Mtu(l);
    i->f0c = obex_l2Peer(l);
    if (i->mtu == 0)
        i->mtu = 0x29b;
    q = (struct obex_l2 *)(l - 4);
    if (q->state == 6) {
        i->f8 = q->fac;
        return 1;
    }
    return 0;
}
