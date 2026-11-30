/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxRing {
    int base;
    unsigned int size;
    unsigned int used;
};

struct SermuxLink {
    void *mux;
    struct SermuxRing ring;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
unsigned char Sermux_CalcFCS(const unsigned char *p, int len) __asm__("FUN_0815d17c");
int SermuxRing_Write(struct SermuxRing *r, const void *p, int len) __asm__("FUN_081640ec");
void Sermux_Process(void *m) __asm__("FUN_0815e768");

extern const unsigned char sermux_version[24] __asm__("d_08350d90+279");
extern const char sermux_teVersion[] __asm__("s_08350ec0");
extern const char sermux_msVersion[] __asm__("s_08350ed0");

int Sermux_SendVersion(struct SermuxLink *l, int process, unsigned char type, unsigned int ver) __asm__("FUN_0815dcd4");

int Sermux_SendVersion(struct SermuxLink *l, int process, unsigned char type, unsigned int ver)
{
    unsigned char frame[24];
    int ret = 1;
    int again = 0;
    unsigned int div;
    unsigned int q;
    int n;
    struct SermuxRing *ring;

    memcpy(frame, sermux_version, 24);
    if (type == 4)
        StarRec_PAL_memcpy(frame + 7, sermux_teVersion, 12);
    else
        StarRec_PAL_memcpy(frame + 7, sermux_msVersion, 12);
    div = 100;
    if (ver >= div * 10)
        return ret;
    do {
        n = 0;
        while (div != 0) {
            q = ver / div;
            if (q != 0) {
                frame[19 + n++] = q + '0';
                ver -= div * q;
            }
            div /= 10;
        }
        frame[6] = type;
        frame[22] = Sermux_CalcFCS(frame + 1, 3);
        ring = &l->ring;
        if (ring->size - ring->used >= 24) {
            SermuxRing_Write(ring, frame, 24);
            if (process != 0) {
                ret = 0;
                Sermux_Process(l->mux);
            } else
                ret = 0;
        }
    } while (again);
    return ret;
}
