/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataCtrl {
    void *owner;
};

struct DataCtrl_sendData {
    struct DataCtrl *m;
    void *resp;
    void *list;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendWarning2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataCtrl_Common_SysCallResp(struct DataCtrl *m, void *resp, const char *name, const char *value) __asm__("FUN_08060dc8");
int sDCtrl_SendData_respDataDecompFunc(struct DataCtrl *m, void *list, char **err) __asm__("FUN_080b5c9c");
void DCtrl_GcfMsgMgr_Call_SendDataCB(void *arg, int status) __asm__("FUN_080b4f0c");

extern const char str_timeout[] __asm__("s_082d35d0");
extern const char str_default[] __asm__("s_082d35e8");
extern const char str_error[] __asm__("s_082d3600");
extern const char msg_respFailed[] __asm__("s_082d3608");
extern const char msg_respFailed2[] __asm__("s_082d3660");
extern const char msg_aborted[] __asm__("s_082d36b4");
extern const char msg_discarded[] __asm__("s_082d3700");

void DCtrl_GcfMsgMgr_Call_SendDataCB(void *arg, int status)
{
    struct DataCtrl_sendData *d = arg;
    char *msg = 0;
    char *err = msg;
    int r;

    if (d == 0)
        return;
    if (d->m != 0) {
        if (status == 1) {
            r = sDCtrl_SendData_respDataDecompFunc(d->m, d->list, &err);
            msg = err;
            if (r != 0) {
                msg = str_timeout;
                if (r != 4)
                    msg = str_default;
            }
            if (DataCtrl_Common_SysCallResp(d->m, d->resp, str_error, msg) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_respFailed);
            else
                d->resp = 0;
            if (err != 0)
                internStarRec_PAL_free(err);
        } else if (status == 2) {
            if (DataCtrl_Common_SysCallResp(d->m, d->resp, str_error, str_default) != 0)
                CDispatcher_SendError2Router(d->m->owner, msg_respFailed2);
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
