/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sml_cfg {
    char pad0[8];
    unsigned char *info;
};

struct smlt;

struct sml {
    char pad0[96];
    int state;
    unsigned short sessionId;
    char pad102[0x40c - 102];
    struct smlt *transports[8];
    struct sml_cfg *cfg;
};

int smlt_Close(struct smlt *t) __asm__("FUN_080b3b30");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int sml_Free(struct sml *s, unsigned short *sessionId) __asm__("FUN_080b3140");

int sml_Free(struct sml *s, unsigned short *sessionId)
{
    unsigned int i;

    if (s == 0)
        return 18;
    if ((unsigned short)s->state != 256)
        return 11;
    for (i = 0; i < s->cfg->info[1]; i++) {
        if (s->transports[i] != 0) {
            if (smlt_Close(s->transports[i]) != 0)
                return 1;
            s->transports[i] = 0;
        }
    }
    if (sessionId != 0)
        *sessionId = s->sessionId;
    internStarRec_PAL_free(s);
    return 0;
}
