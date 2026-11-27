/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm_resMgr {
    char pad0[0x74];
    void *ctp;
    char pad78[0x134 - 0x78];
    void *sema;
    int stop;
};

int StarRec_PAL_SemaSignal(void *s) __asm__("FUN_08047e24");
void *dispatch_block(void *ctp) __asm__("FUN_08049308");
int dispatch_handler(void *ctp) __asm__("FUN_0804680c");

void *MediaRm_ResMgrThread(struct MediaRm_resMgr *rm) __asm__("FUN_081fec1c");

void *MediaRm_ResMgrThread(struct MediaRm_resMgr *rm)
{
    int err = 0;
    void *ctp;

    if (rm == 0)
        goto out;
    if (StarRec_PAL_SemaSignal(rm->sema) != 0)
        return 0;
    while (rm->stop == 0) {
        ctp = dispatch_block(rm->ctp);
        rm->ctp = ctp;
        if (ctp == 0)
            err = 5;
        else if (rm->stop != 1 && dispatch_handler(ctp) != 0)
            err = 5;
        if (err != 0)
            return 0;
    }
out:
    return 0;
}
