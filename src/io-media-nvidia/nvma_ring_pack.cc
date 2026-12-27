/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct nvma_ring {
    int handle;
    void *dev;
    int cur;
    int max;
    int end;
    int put;
    unsigned int *buf;
    unsigned char flush;
    char pad1d[64 - 29];
    char b64;
    unsigned char ext;
    char pad66[2];
    int chan;
};

extern const unsigned char nvma_ring_slots[][64] __asm__("d_083750d8");
void nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
const unsigned int *nvma_ring_pack(nvma_ring *r, const unsigned int *a, int fmt) __asm__("FUN_081609e0");

const unsigned int *nvma_ring_pack(nvma_ring *r, const unsigned int *a, int fmt)
{
    unsigned int buf[32];
    unsigned int *w;
    unsigned int p, v;
    unsigned int mask = 0;
    int n = 0;
    if (fmt == 3) {
        for (;; a++) {
            v = *a & 0x0fff0000;
            p = (*a >> 1) & 63;
            unsigned int bit = 1 << (p >> 1);
            w = &buf[p >> 1];
            if (p & 1) {
                v >>= 10;
                if (mask & bit) {
                    *w = (*w ^ 0x40000) | v;
                } else {
                    *w = (p >> 1) * 2 | v | 0x80000000;
                    mask |= bit;
                    n++;
                }
            } else {
                v <<= 3;
                if (mask & bit) {
                    *w = (*w ^ 0x80000000) | v;
                } else {
                    *w = p | v | 0x40000;
                    mask |= bit;
                    n++;
                }
            }
            if (*a & 1)
                break;
        }
    } else {
        const unsigned char *t = nvma_ring_slots[fmt];
        int i = -1;
        for (;; a++) {
            v = *a & 0x0fff0000;
            p = t[i += ((*a >> 1) & 63) + 1];
            unsigned int bit = 1 << (p >> 1);
            w = &buf[p >> 1];
            if (p & 1) {
                v >>= 10;
                if (mask & bit) {
                    *w = (*w ^ 0x40000) | v;
                } else {
                    *w = (p >> 1) * 2 | v | 0x80000000;
                    mask |= bit;
                    n++;
                }
            } else {
                v <<= 3;
                if (mask & bit) {
                    *w = (*w ^ 0x80000000) | v;
                } else {
                    *w = p | v | 0x40000;
                    mask |= bit;
                    n++;
                }
            }
            if (*a & 1)
                break;
        }
    }
    w = buf;
    nvma_ring_reserve(r, n + 1);
    if (r->ext)
        r->buf[r->put++] = (r->chan << 8) | 0x60000003;
    else
        r->buf[r->put++] = 0x60000000;
    unsigned int *q = r->buf + r->put;
    while (mask > 1) {
        if (mask & 1)
            *q++ = *w;
        mask >>= 1;
        w++;
    }
    *w |= 1;
    *q = *w;
    r->put += n;
    return a + 1;
}
