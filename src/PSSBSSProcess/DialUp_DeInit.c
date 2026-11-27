/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DialUp {
    void *owner;
    void *msgMgr;
    void *procList;
};

int DialUp_ProcListDestroy(void **list) __asm__("FUN_08161ca8");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DialUp_DeInit(struct DialUp **pp) __asm__("FUN_08161548");

int DialUp_DeInit(struct DialUp **pp)
{
    struct DialUp *d = *pp;

    DialUp_ProcListDestroy(&d->procList);
    GCFMsgMgr_DeInit(&d->msgMgr);
    internStarRec_PAL_free(d);
    return 0;
}
