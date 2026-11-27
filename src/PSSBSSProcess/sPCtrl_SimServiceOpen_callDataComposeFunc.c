/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SimServiceOpen_req {
    void *owner;
    int sap_handle;
    char *sap_read_name;
    char *sap_write_name;
    int nad_handle;
    int dlci;
    char *nad_phone_name;
    char *nad_read_name;
    char *nad_write_name;
};

struct SimServiceOpen_resp {
    void *owner;
    int result;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int PCtrl_GetSimServiceResultID(const char *s, int *out) __asm__("FUN_08149844");
int sPCtrl_SimServiceOpen_callDataComposeFunc(void *gcf, struct SimServiceOpen_req *req) __asm__("FUN_08146438");
int sPCtrl_SimServiceOpen_respDataDecompFunc(void *gcf, struct SimServiceOpen_resp *resp) __asm__("FUN_08146568");

extern const char msg_composeBadGcf[] __asm__("s_0833d4c0");
extern const char id_sap_handle[] __asm__("s_0833d514");
extern const char msg_sapHandleFailed[] __asm__("s_0833d520");
extern const char id_sap_read_name[] __asm__("s_0833d588");
extern const char msg_sapReadNameFailed[] __asm__("s_0833d598");
extern const char id_sap_write_name[] __asm__("s_0833d604");
extern const char msg_sapWriteNameFailed[] __asm__("s_0833d614");
extern const char id_nad_handle[] __asm__("s_0833d680");
extern const char id_dlci[] __asm__("s_0833d68c");
extern const char msg_nadHandleFailed[] __asm__("s_0833d694");
extern const char id_nad_phone_name[] __asm__("s_0833d6fc");
extern const char msg_nadPhoneNameFailed[] __asm__("s_0833d70c");
extern const char id_nad_read_name[] __asm__("s_0833d778");
extern const char msg_nadReadNameFailed[] __asm__("s_0833d788");
extern const char id_nad_write_name[] __asm__("s_0833d7f4");
extern const char msg_nadWriteNameFailed[] __asm__("s_0833d804");
extern const char msg_decompBadGcf[] __asm__("s_0833d870");
extern const char id_result[] __asm__("s_0833b794");
extern const char msg_resultFailed[] __asm__("s_0833d8c0");
extern const char msg_resultIdFailed[] __asm__("s_0833d924");

int sPCtrl_SimServiceOpen_callDataComposeFunc(void *gcf, struct SimServiceOpen_req *req)
{
    int ret = 0;

    if (req == 0 || req->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_composeBadGcf);
    } else if (GCFStruct_AppendIntFV(gcf, id_sap_handle, req->sap_handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_sapHandleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_sap_read_name, req->sap_read_name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_sapReadNameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_sap_write_name, req->sap_write_name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_sapWriteNameFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_nad_handle, req->nad_handle) != 0
               || GCFStruct_AppendIntFV(gcf, id_dlci, req->dlci) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_nadHandleFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_nad_phone_name, req->nad_phone_name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_nadPhoneNameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_nad_read_name, req->nad_read_name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_nadReadNameFailed);
    } else if (GCFStruct_AppendStringFV(gcf, id_nad_write_name, req->nad_write_name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_nadWriteNameFailed);
    }
    return ret;
}

int sPCtrl_SimServiceOpen_respDataDecompFunc(void *gcf, struct SimServiceOpen_resp *resp)
{
    int ret = 0;
    int busy;
    const char *ident = 0;

    asm ("" : "=r" (busy));
    if (resp == 0 || resp->owner == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(resp->owner, msg_decompBadGcf);
    } else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultFailed);
    } else if (PCtrl_GetSimServiceResultID(ident, &resp->result) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(resp->owner, msg_resultIdFailed);
    }
    asm volatile ("" : : "r" (busy));
    return ret;
}
