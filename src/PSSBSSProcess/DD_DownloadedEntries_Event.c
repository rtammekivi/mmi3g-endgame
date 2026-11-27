/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    int pad4[4];
    void *eventMgr;
    char pad18[0x418 - 24];
    int downloadedEntries;
};

struct DD_DownloadedEntries_Event_evt {
    struct DD *inst;
    int f1;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int sDD_DownloadedEntries_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08084cac");
int DD_DownloadedEntries_Event(struct DD *p) __asm__("FUN_08084c40");

extern const char str_downloadedEntries[] __asm__("s_0829210c");
extern const char msg_sendFailed[] __asm__("s_08292124");

int DD_DownloadedEntries_Event(struct DD *p)
{
    int ret = 0;
    struct DD_DownloadedEntries_Event_evt evt;
    int r;

    if (p == 0)
        ret = 1;
    else {
        evt.inst = p;
        evt.f1 = p->downloadedEntries;
        r = EventMgr_Send(p->eventMgr, str_downloadedEntries, &evt, sDD_DownloadedEntries_eventDataComposeFunc);
        if (r != 0 && r != 3) {
            ret = 1;
            CDispatcher_SendError2Router(p->owner, msg_sendFailed);
        }
    }
    return ret;
}
