/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int phoneState;
    int modemOpen;
    char pade8[0xff8 - 0xe8];
    unsigned int modemState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_ProcessNADModemState(void *handle, unsigned int state) __asm__("FUN_0812b254");
int sPhone_ModemOpenCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813e300");

extern const char msg_moInvalid[] __asm__("s_08333820");
extern const char msg_moType[] __asm__("s_08333850");
extern const char msg_moRespHeader[] __asm__("s_08333884");
extern const char msg_moNotOpen[] __asm__("s_083338c8");
extern const char msg_moAlreadyOpen[] __asm__("s_083338f4");
extern const char msg_moModemState[] __asm__("s_08333934");
extern const char id_result[] __asm__("s_08318674");
extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_moResp[] __asm__("s_08333978");

int sPhone_ModemOpenCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    void *resp = 0;
    struct sPhone *p = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_moInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_moType);
            err = 1;
        } else if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_moRespHeader);
            err = 1;
        } else if (p->phoneState == 2)
            CDispatcher_SendError2Router(p->owner, msg_moNotOpen);
        else if (p->modemOpen == 1)
            CDispatcher_SendError2Router(p->owner, msg_moAlreadyOpen);
        else {
            p->modemOpen = 1;
            if (sPhone_ProcessNADModemState(p, p->modemState) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_moModemState);
                err = 1;
            } else if (sPhone_SendGCFResp(p, resp, id_result, res_ok) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_moResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
