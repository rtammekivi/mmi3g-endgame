/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
    char pad04[0x48 - 0x04];
    void *sysCallMgr;
    void *gcfMsgMgr;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int SysCallMgr_AbortAll(void *m) __asm__("FUN_080490d8");
int SysCallMgr_DeInit(void **m) __asm__("FUN_08047008");
int GCFMsgMgr_DeInit(void **m) __asm__("FUN_08046d68");
int StarRec_LL_getFirst(void *list, void **e) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void **e) __asm__("FUN_08047e5c");
int StarRec_LL_deInit(void **list) __asm__("FUN_08046be0");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

extern const char msg_abortAll[] __asm__("s_08260190");
extern const char msg_sysCallMgr[] __asm__("s_082601d0");
extern const char msg_gcfMsgMgr[] __asm__("s_08260208");
extern const char msg_list[] __asm__("s_0826024c");

int DataCtrl_DeInit(struct DataCtrl **pp) __asm__("FUN_0805fe6c");

int DataCtrl_DeInit(struct DataCtrl **pp)
{
    int err = 0;
    struct DataCtrl *c;

    if (pp == 0)
        err = 1;
    else if ((c = *pp) == 0)
        err = 1;
    else {
        if (c->sysCallMgr != 0) {
            if (SysCallMgr_AbortAll(c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_abortAll);
            }
            if (SysCallMgr_DeInit(&c->sysCallMgr) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_sysCallMgr);
            }
        }
        if (c->gcfMsgMgr != 0 && GCFMsgMgr_DeInit(&c->gcfMsgMgr) != 0) {
            err = 1;
            CDispatcher_SendError2Router(c->owner, msg_gcfMsgMgr);
        }
        if (c->list != 0) {
            void *e = 0;

            if (StarRec_LL_getFirst(c->list, &e) == 0) {
                while (e != 0) {
                    internStarRec_PAL_free(e);
                    e = 0;
                    StarRec_LL_getNext(c->list, &e);
                }
            }
            if (StarRec_LL_deInit(&c->list) != 0) {
                err = 1;
                CDispatcher_SendError2Router(c->owner, msg_list);
            }
        }
        internStarRec_PAL_free(*pp);
        *pp = 0;
    }
    return err;
}
