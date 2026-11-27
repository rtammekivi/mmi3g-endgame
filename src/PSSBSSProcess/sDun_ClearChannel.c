/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DunChannel {
    char name[0x44];
    char peer[0x4c];
    int rxLen;
    char *rxBuf;
    int rxPos;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void sDun_ClearChannel(struct DunChannel *c) __asm__("FUN_081667f8");

void sDun_ClearChannel(struct DunChannel *c)
{
    c->name[0] = 0;
    c->peer[0] = 0;
    c->rxLen = 0;
    c->rxPos = 0;
    if (c->rxBuf != 0) {
        internStarRec_PAL_free(c->rxBuf);
        c->rxBuf = 0;
    }
}
