/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcData {
    char name[0xf0];
};

struct RcCtrl {
    void *owner;
    char pad4[0x10 - 4];
    unsigned int nRcData;
    struct RcData *rcData;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sRcCtrl_GetRcDataPtrByName(struct RcCtrl *rc, const char *pRcName, struct RcData **ppRcData) __asm__("FUN_0811b7b8");

extern const char msg_badRcName[] __asm__("s_08307ed0");
extern const char msg_badPpRcData[] __asm__("s_08307f0c");

int sRcCtrl_GetRcDataPtrByName(struct RcCtrl *rc, const char *pRcName, struct RcData **ppRcData)
{
    int ret = 1;
    unsigned int i = 0;

    if (rc != 0) {
        if (pRcName == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badRcName);
        else if (ppRcData == 0)
            CDispatcher_SendError2Router(rc->owner, msg_badPpRcData);
        else {
            *ppRcData = 0;
            for (; i < rc->nRcData; i++) {
                if (StarRec_PAL_strcmp(rc->rcData[i].name, pRcName) == 0) {
                    ret = 0;
                    *ppRcData = &rc->rcData[i];
                    i = rc->nRcData;
                }
            }
        }
    }
    return ret;
}
