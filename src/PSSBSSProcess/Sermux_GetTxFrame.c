/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxRing {
    char pad0[0x24];
};

struct SermuxLink {
    void *mux;
    struct SermuxRing ring;
    char pad28[0x30 - 0x28];
    int flag;
    unsigned int rxlen;
    unsigned char rxbuf[36];
    unsigned int txlen;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int Sermux_FlushCtrl(struct SermuxLink *l, void *dst, unsigned int *plen) __asm__("FUN_0815ddd8");
int SermuxRing_ReadFrame(struct SermuxRing *r, unsigned char *buf, unsigned int *plen) __asm__("FUN_0815e350");

int Sermux_GetTxFrame(struct SermuxLink *l, void *dst, unsigned int *plen) __asm__("FUN_0815e400");

int Sermux_GetTxFrame(struct SermuxLink *l, void *dst, unsigned int *plen)
{
    unsigned int len = *plen;
    unsigned int n;
    int ret = 3;

    if (l->txlen != 0)
        ret = Sermux_FlushCtrl(l, dst, &len);
    if (ret != 0 && l->flag != 1) {
        n = 30;
        ret = SermuxRing_ReadFrame(&l->ring, l->rxbuf, &n);
        if (ret == 0) {
            StarRec_PAL_memcpy(dst, l->rxbuf, n);
            len = n;
            l->rxlen = n;
            l->flag = 1;
        }
    }
    *plen = len;
    return ret;
}
