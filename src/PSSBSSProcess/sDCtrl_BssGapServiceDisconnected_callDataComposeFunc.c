/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ServiceDisconnected_req {
    int error;
    int handle;
    int reason;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssGapError_toStr(int v, const char **out) __asm__("FUN_08060c40");
int BssDisconnectReason_toStr(int v, const char **out) __asm__("FUN_08060c08");

extern const char id_error[] __asm__("s_082d5020");
extern const char id_handle[] __asm__("s_082d58ac");
extern const char id_reason[] __asm__("s_082d5a34");

int sDCtrl_BssGapServiceDisconnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_080b6970");

int sDCtrl_BssGapServiceDisconnected_callDataComposeFunc(void *gcf, void *arg)
{
    struct ServiceDisconnected_req *req = arg;
    int ret = 0;
    const char *error = 0;
    const char *reason = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (BssGapError_toStr(req->error, &error) != 0)
        ret = 1;
    else if (BssDisconnectReason_toStr(req->reason, &reason) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_error, error) != 0)
        ret = 1;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_reason, reason) != 0)
        ret = 1;
    return ret;
}
