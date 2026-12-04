/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt;

struct sml {
    char pad0[96];
    unsigned char phase;
    unsigned char tgt;
    char pad98[0x40c - 98];
    struct smlt *transports[8];
};

int smlc_Abort(void) __asm__("FUN_080c4800");
int smlc_Close(void) __asm__("FUN_080c416c");
int smlt_Abort(struct smlt *t) __asm__("FUN_080b3b44");

int sml_Abort(void *h) __asm__("FUN_080b3078");

int sml_Abort(void *h)
{
    int ret = 2;
    struct sml *s = h;

    if (s == 0)
        return 18;
    switch (s->phase) {
    case 2:
        ret = smlc_Abort();
        if (ret != 0) {
            if (ret != 11)
                break;
        } else {
            ret = smlc_Close();
            s->phase = 4;
            if (s->tgt == 1)
                ret = 0;
            else {
                ret = smlt_Abort(s->transports[s->tgt]);
                if (ret == 1)
                    ret = 2;
            }
            if (ret == 0) {
                s->phase = 0;
                s->tgt = 1;
            }
            break;
        }
        ret = 2;
        break;
    case 1:
        ret = 1;
        break;
    case 0:
        ret = 0;
        break;
    }
    if (ret == 0 && s->phase != 0)
        ret = 2;
    return ret;
}
