typedef struct IoBuf {
    unsigned char *base;
    unsigned char *ptr;
    unsigned int cap;
    unsigned int len;
    int w16;
    int w20;
} IoBuf;

typedef struct IoD {
    char p0[28];
    IoBuf *b;
    char p32[16];
    int w48;
    int w52;
} IoD;

typedef struct BomEnt {
    const char *s;
    int n;
} BomEnt;

extern BomEnt io_bom_tab[] __asm__("d_0007efa4") __attribute__((visibility("hidden")));
extern int io_fill(IoD *h, void *p, unsigned int n, int *got) __asm__("FUN_0001a2f4");
extern int io_f1a880(IoD *h, int k) __asm__("FUN_0001a880");
extern void *StarRec_PAL_memset(void *d, int c, unsigned int n);
extern void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n);
extern int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);

unsigned int io_bomdet(IoD *h, int flag) __asm__("FUN_0001a8d4");

unsigned int io_bomdet(IoD *h0, int flag)
{
    register IoD *h __asm__("r8") = h0;
    register unsigned int rc __asm__("r10") = 1;
    char buf[4];
    int got;
    int extra = 0;
    int k;
    register int e __asm__("r2");
    register int z __asm__("r1");
    int save;
    IoBuf *b;

    if (h != 0) {
        StarRec_PAL_memset(buf, 0x55, 4);
        rc = io_fill(h, buf, 4, &got);
        z = rc == 0;
        e = rc == 5;
        if (z | e) {
            rc = rc & (e - 1);
            h->w48 = 1;
            k = 1;
            do {
                if (StarRec_PAL_strncmp(buf, io_bom_tab[k].s, io_bom_tab[k].n) == 0) {
                    rc = io_f1a880(h, k);
                    h->w48 = 2;
                    extra = io_bom_tab[k].n;
                    h->w52 = extra;
                    if (flag == 1) {
                        StarRec_PAL_memcpy(h->b->base, buf + io_bom_tab[k].n, got - io_bom_tab[k].n);
                        h->b->len = got - io_bom_tab[k].n;
                    }
                }
                k++;
            } while (k < 6 && h->w48 != 2);
            if (rc == 0 && flag == 1) {
                b = h->b;
                save = b->w20;
                if (h->w48 == 1) {
                    StarRec_PAL_memcpy(b->base, buf, got);
                    { IoBuf *t = h->b; t->w20 = save; t->len = got; }
                    extra = 4;
                }
                { IoBuf *q = h->b; rc = io_fill(h, q->base + q->len, q->cap - q->len, &got); }
                if (h->w48 == 1)
                    h->b->w20 = save;
                else
                    h->b->w20 = save + extra;
                z = rc == 0;
                e = rc == 5;
                if (z | e)
                    rc = rc & (e - 1);
            }
        }
    }
    return rc;
}
