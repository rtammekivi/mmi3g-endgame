/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxRing {
    char pad0[0x20];
    int busy;
};

unsigned int SermuxRing_Read(struct SermuxRing *r, void *p, unsigned int len) __asm__("FUN_08164180");
void SermuxRing_Flush(struct SermuxRing *r) __asm__("FUN_081640cc");

int SermuxRing_ReadFrame(struct SermuxRing *r, unsigned char *buf, unsigned int *plen) __asm__("FUN_0815e350");

int SermuxRing_ReadFrame(struct SermuxRing *r, unsigned char *buf, unsigned int *plen)
{
    int ret = 0;
    unsigned int n;
    unsigned int total;
    unsigned char *q;
    unsigned int c;

    if (r->busy == 0) {
        if (*plen <= 5)
            ret = 5;
        else if (SermuxRing_Read(r, buf, 6) == 6) {
            q = buf + 3;
            c = *q++;
            n = c >> 1;
            if (!(c & 1))
                n += ((*q >> 1) << 7) + 1;
            total = n + 6;
            if (total <= *plen) {
                if (SermuxRing_Read(r, buf + 6, n) == n)
                    *plen = total;
                else
                    ret = 1;
            } else {
                ret = 5;
                SermuxRing_Flush(r);
            }
        } else
            ret = 1;
    } else
        ret = 1;
    if (ret != 0)
        *plen = 0;
    return ret;
}
