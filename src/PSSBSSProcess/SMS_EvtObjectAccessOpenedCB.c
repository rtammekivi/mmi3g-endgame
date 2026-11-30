/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[256];
    int simReady;
    int phoneAvail;
    char pad268[4];
    int btAvail;
    char pad114[0x168 - 0x114];
    void *oaCore;
    void *oaMgr;
};

extern const char msg_opened[] __asm__("s_082aa298");
extern const char s_default[] __asm__("s_082aa2e8");
extern const char msg_getCore[] __asm__("s_082aa2f0");
extern const char msg_checkFailed[] __asm__("s_082aa370");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ObjectAccessMgr_GetObjectAccessCore(void *mgr, const char *group, void **core) __asm__("FUN_080743f8");
int SMS_GetControlMode(struct SMS *m) __asm__("FUN_080918e8");
int sSMS_CheckAvailability(struct SMS *m, int btAvail, int simReady, int phoneAvail) __asm__("FUN_0809298c");

void SMS_EvtObjectAccessOpenedCB(void *pUserData) __asm__("FUN_08094de4");

void SMS_EvtObjectAccessOpenedCB(void *pUserData)
{
    struct SMS *m = pUserData;
    int r;

    if (pUserData == 0)
        return;
    CDispatcher_SendInfo2Router(m->owner, msg_opened);
    r = ObjectAccessMgr_GetObjectAccessCore(m->oaMgr, s_default, &m->oaCore);
    if (r != 1)
        CDispatcher_SendError2Router(m->owner, msg_getCore);
    else if (SMS_GetControlMode(m) == 2) {
        if (sSMS_CheckAvailability(m, r, m->simReady, m->phoneAvail) != 1)
            CDispatcher_SendError2Router(m->owner, msg_checkFailed);
    } else
        m->btAvail = r;
}
