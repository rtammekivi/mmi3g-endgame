/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaCtrl {
    void *owner;
    char pad4[0x1c - 4];
    void *gcfMsgMgr;
};

struct MediaCtrl_sendData {
    struct MediaCtrl *m;
    void *resp;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int MCtrl_SendGCFResp(struct MediaCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_081fbbc4");
int sMCtrl_SendDataResult(struct MediaCtrl *m, void *list, char **err) __asm__("FUN_0822dd20");
void MCtrl_GcfMsgMgr_Call_SendDataCB(void *arg, int status) __asm__("FUN_0822a048");

extern const char str_timeout[] __asm__("s_08390fa4");
extern const char str_default[] __asm__("s_08390fbc");
extern const char str_error[] __asm__("s_08390fd4");
extern const char msg_respFailed[] __asm__("s_08390fdc");
extern const char msg_aborted[] __asm__("s_0839102c");
extern const char msg_discarded[] __asm__("s_08391074");

void MCtrl_GcfMsgMgr_Call_SendDataCB(void *arg, int status)
{
    struct MediaCtrl_sendData *d = arg;
    char *msg = 0;
    char *err = msg;
    int r;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            r = sMCtrl_SendDataResult(d->m, d->list, &err);
            msg = err;
            if (r != 0) {
                msg = str_timeout;
                if (r != 4)
                    msg = str_default;
            }
            if (MCtrl_SendGCFResp(d->m, d->resp, str_error, msg) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_respFailed);
            else
                d->resp = 0;
            if (err != 0)
                internStarRec_PAL_free(err);
        } else if (status == 2) {
            if (MCtrl_SendGCFResp(d->m, d->resp, str_error, str_default) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_respFailed);
            else
                d->resp = 0;
            if (d->list != 0)
                StringList_Destroy(d->list);
            CDispatcher_SendWarning2Router(d->m->owner, msg_aborted);
        } else {
            if (d->list != 0)
                StringList_Destroy(d->list);
            CDispatcher_SendWarning2Router(d->m->owner, msg_discarded);
        }
    }
    if (d->resp != 0)
        GCFStruct_FreeGCFStruct(d->resp);
    internStarRec_PAL_free(d);
}
