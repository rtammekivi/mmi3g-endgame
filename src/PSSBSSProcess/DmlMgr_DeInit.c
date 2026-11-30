/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
    void *f12;
    void *sysCallMgr;
    void *gcfMsgMgr;
    char pad24[48 - 24];
    const char *path;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");

extern const char msg_abortAllFailed[] __asm__("s_0823f080");
extern const char msg_sysCallDeInitFailed[] __asm__("s_0823f0c0");
extern const char msg_gcfDeInitFailed[] __asm__("s_0823f0f4");
extern const char msg_saveFailed[] __asm__("s_0823f138");
extern const char msg_listDeInitFailed[] __asm__("s_0823f158");

int DmlMgr_DeInit(struct DmlMgr **pp) __asm__("FUN_08049830");

int DmlMgr_DeInit(struct DmlMgr **pp)
{
    int ret = 0;
    struct DmlMgr *m;

    if (pp == 0)
        ret = 1;
    else if ((m = *pp) == 0)
        ret = 1;
    else {
        if (m->sysCallMgr != 0) {
            if (SysCallMgr_AbortAll(m->sysCallMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_abortAllFailed);
            }
            if (SysCallMgr_DeInit(&m->sysCallMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sysCallDeInitFailed);
            }
        }
        if (m->gcfMsgMgr != 0) {
            if (GCFMsgMgr_DeInit(&m->gcfMsgMgr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_gcfDeInitFailed);
            }
        }
        if (m->devList != 0) {
            if (DmlMgrDeviceList_Save(m->devList, m->path) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_saveFailed);
            }
            if (DmlMgrDeviceList_Destroy(&m->devList) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_listDeInitFailed);
            }
        }
        if (m->f12 != 0) {
            internStarRec_PAL_free(m->f12);
            m->f12 = 0;
        }
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}
