/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x28 - 0x04];
    void *oaMgr;
    void *oaMgrSimuCS;
    void *oaCore;
    char pad34[0x74 - 0x34];
    int simReady;
    int phoneAvail;
    char pad7c[4];
    int btAvail;
    int devAvail;
};

extern const char msg_opened[] __asm__("s_0828d218");
extern const char s_default[] __asm__("s_0828d12c");
extern const char msg_getCore[] __asm__("s_0828d278");
extern const char msg_checkFailed[] __asm__("s_0828d304");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ObjectAccessMgr_GetObjectAccessCore(void *mgr, const char *group, void **core) __asm__("FUN_080743f8");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int sDeviceData_CheckAvailability(struct DD *m, int btAvail, int devAvail, int simReady, int phoneAvail) __asm__("FUN_0807c114");

void DeviceData_EvtObjectAccessSimuCSOpenedCB(void *pUserData) __asm__("FUN_0807f9b8");

void DeviceData_EvtObjectAccessSimuCSOpenedCB(void *pUserData)
{
    struct DD *dd = pUserData;
    int r;

    if (pUserData == 0)
        return;
    if (dd->oaMgr != dd->oaMgrSimuCS)
        CDispatcher_SendInfo2Router(dd->owner, msg_opened);
    r = ObjectAccessMgr_GetObjectAccessCore(dd->oaMgrSimuCS, s_default, &dd->oaCore);
    if (r != 1)
        CDispatcher_SendError2Router(dd->owner, msg_getCore);
    else if (DeviceData_GetControlMode(dd) == 2) {
        if (sDeviceData_CheckAvailability(dd, dd->btAvail, r, dd->simReady, dd->phoneAvail) != 1)
            CDispatcher_SendError2Router(dd->owner, msg_checkFailed);
    } else
        dd->devAvail = r;
}
