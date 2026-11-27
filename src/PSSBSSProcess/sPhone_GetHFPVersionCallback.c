/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xc88 - 0xe4];
    int hfpUnsupported;
    char padc8c[0xf9c - 0xc8c];
    int hfpVersion;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_GetHFPVersionCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813aa8c");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char res_notSupported[] __asm__("s_0831944c");
extern const char id_result[] __asm__("s_08318674");
extern const char id_hfpVersion[] __asm__("s_08321c14");
extern const char msg_hvInvalid[] __asm__("s_08330884");
extern const char msg_hvType[] __asm__("s_083308b8");
extern const char msg_hvRespHeader[] __asm__("s_083308f0");
extern const char msg_hvNotOpen[] __asm__("s_08330938");
extern const char msg_hvParam[] __asm__("s_0833096c");
extern const char msg_hvAppendInt[] __asm__("s_083309a0");
extern const char msg_hvAppendIdent[] __asm__("s_083309e0");
extern const char msg_hvSend[] __asm__("s_08330a24");
extern const char msg_hvResp[] __asm__("s_08330a70");

static int sPhone_SendGetHFPVersionResp(struct sPhone *p, void *gcf, int version, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_hvParam);
        err = 1;
    } else if (GCFStruct_AppendIntFV(gcf, id_hfpVersion, version) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_hvAppendInt);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_hvAppendIdent);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_hvSend);
        err = 1;
    }
    return err;
}

int sPhone_GetHFPVersionCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    void *resp = 0;
    int version = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_hvInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_hvType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_hvRespHeader);
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hvNotOpen);
                result = res_notOpen;
            } else if (p->hfpUnsupported == 0)
                version = p->hfpVersion;
            else
                result = res_notSupported;
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (sPhone_SendGetHFPVersionResp(p, resp, version, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_hvResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
