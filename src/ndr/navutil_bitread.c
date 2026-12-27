/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb */
typedef struct BitStream {
    const unsigned char *p;
    int ok;
    unsigned acc;
    int nbits;
} BitStream;

int bitRead(BitStream *s, unsigned long *out, int n) __asm__("FUN_0808094a");
int bitRead(BitStream *s, unsigned long *out, int n)
{
    unsigned v;
    int shift;

    if (!s)
        return -1;
    if (!out || n <= 0 || n > 32 || !s->ok) {
        s->ok = 0;
        return -1;
    }
    v = 0;
    shift = 0;
    for (;;) {
        int have = s->nbits;
        unsigned c;
        if (have >= n) {
            v |= (s->acc & ((1u << n) - 1)) << shift;
            s->nbits -= n;
            s->acc >>= n;
            *out = v;
            return 0;
        }
        if (have > 0) {
            v |= s->acc << shift;
            n -= have;
            shift += have;
            s->nbits = 0;
            s->acc = 0;
        }
        c = *s->p;
        if (c > 36) {
            c -= 37;
            if (c > 127) {
                s->ok = 0;
                return -1;
            }
            s->acc |= c << s->nbits;
            s->nbits += 7;
            s->p++;
        } else {
            s->ok = 0;
            return -1;
        }
    }
}
