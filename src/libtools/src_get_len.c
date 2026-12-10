typedef struct SrcSub {
    unsigned int a;
    unsigned int b;
    unsigned int c;
} SrcSub;

typedef struct SrcLen {
    unsigned int w0;
    unsigned int f4;
    unsigned int f8;
    unsigned int w12;
    unsigned int f16;
    unsigned int f20;
    unsigned int w24[3];
    unsigned int f36;
    int mode;
} SrcLen;

int src_get_len(SrcLen *h, int sel, unsigned int *out) __asm__("FUN_000252e4");

int src_get_len(SrcLen *h, int sel, unsigned int *out)
{
    int rc = 0x30003;
    unsigned int v = 0;

    if (out != 0) {
        rc = 0x38001;
        if (h != 0) {
            rc = 0;
            if (sel == 1) {
                if (h->mode == 2) {
                    unsigned int n = h->f36 - 1;
                    unsigned int s = h->f4 + n * h->f8;
                    int r;

                    s += (n * ((SrcSub *)((char *)h + 64))->c) >> 15;
                    r = (s >> 15) + h->f16 - h->f20;
                    v = r >= 0 ? r + 1 : 0;
                } else
                    v = h->f36;
            } else
                rc = 0x38002;
        }
        *out = v;
    }
    return rc;
}
