/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev {
    char pad00[0xa8];
    void *sysCallMgr;
    void *codecMgr;
    void *phoneCtrl;
};

int TTYdev_PhoneCtrlDeInit(void **p) __asm__("FUN_08160110");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int StarRec_StrCodecMgrDeInit(void **mgr) __asm__("FUN_08048e1c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int TTYdev_DeInit(struct TTYdev **pp) __asm__("FUN_0815f330");

int TTYdev_DeInit(struct TTYdev **pp)
{
    struct TTYdev *t = *pp;

    TTYdev_PhoneCtrlDeInit(&t->phoneCtrl);
    SysCallMgr_DeInit(&t->sysCallMgr);
    StarRec_StrCodecMgrDeInit(&t->codecMgr);
    internStarRec_PAL_free(t);
    return 0;
}
