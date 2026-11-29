/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_state {
    int f0;
    unsigned char state;
};

struct smlt {
    char pad[32];
    struct smlt_state *st;
    char pad24[52 - 36];
    char obex[4];
};

int obex_stop(void *o) __asm__("FUN_081e323c");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int smlt_Free(struct smlt *t) __asm__("FUN_080b3ce8");

int smlt_Free(struct smlt *t)
{
    int ret;

    if (t->st->state != 1)
        return 0;
    ret = obex_stop(t->obex);
    if (ret == 0)
        StarRec_PAL_free(t);
    return ret;
}
