/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev {
    char pad00[0xa8];
    void *sysCallMgr;
    void *codecMgr;
    void *phoneCtrl;
};

int TTYdev_PhoneCtrlRecvResp(void *pc, void *msg) __asm__("FUN_0816024c");
int SysCallMgr_RecvResp(void *mgr, void *resp) __asm__("FUN_080480e0");
int sTTYdev_RespMsgCallback(struct TTYdev *t, void *msg) __asm__("FUN_0815f15c");

int sTTYdev_RespMsgCallback(struct TTYdev *t, void *msg)
{
    if (msg == 0)
        return 1;
    if (TTYdev_PhoneCtrlRecvResp(t->phoneCtrl, msg) == 1)
        return 0;
    SysCallMgr_RecvResp(t->sysCallMgr, msg);
    return 0;
}
