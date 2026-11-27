/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssOppClientDisconnect_req {
    void *owner;
    const char *address;
    int handle;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sVCardDyn_BssOppClientDisconnect_callDataCompFunc(void *gcf, void *arg) __asm__("FUN_0809f744");

extern const char msg_invalidParam[] __asm__("s_082ba774");
extern const char id_address[] __asm__("s_082b92ac");
extern const char msg_addressFailed[] __asm__("s_082ba7d0");
extern const char id_handle[] __asm__("s_082b86ac");
extern const char msg_handleFailed[] __asm__("s_082ba840");

int sVCardDyn_BssOppClientDisconnect_callDataCompFunc(void *gcf, void *arg)
{
    struct BssOppClientDisconnect_req *req = arg;
    int ret = 0;

    if (req == 0)
        ret = 2;
    else if (gcf == 0) {
        ret = 2;
        CDispatcher_SendError2Router(req->owner, msg_invalidParam);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, req->address) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_addressFailed);
    } else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(req->owner, msg_handleFailed);
    }
    return ret;
}
