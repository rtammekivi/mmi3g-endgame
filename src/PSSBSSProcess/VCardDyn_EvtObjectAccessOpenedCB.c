/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad04[0x18 - 0x04];
    void *oaMgr;
    char pad1c[0x4c - 0x1c];
    void *oaCore;
    char pad50[0x64 - 0x50];
    int oaOpened;
};

extern const char msg_opened[] __asm__("s_082b6910");
extern const char s_default[] __asm__("s_082b6964");
extern const char msg_getCore[] __asm__("s_082b696c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int ObjectAccessMgr_GetObjectAccessCore(void *mgr, const char *group, void **core) __asm__("FUN_080743f8");

void VCardDyn_EvtObjectAccessOpenedCB(void *pUserData) __asm__("FUN_0809d450");

void VCardDyn_EvtObjectAccessOpenedCB(void *pUserData)
{
    struct VCardDyn *vc = pUserData;
    int r;

    if (pUserData == 0)
        return;
    CDispatcher_SendInfo2Router(vc->owner, msg_opened);
    r = ObjectAccessMgr_GetObjectAccessCore(vc->oaMgr, s_default, &vc->oaCore);
    if (r != 1)
        CDispatcher_SendError2Router(vc->owner, msg_getCore);
    else
        vc->oaOpened = r;
}
