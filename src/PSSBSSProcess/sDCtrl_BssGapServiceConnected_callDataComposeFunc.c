/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ServiceConnected_req {
    int handle;
    int error;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int BssGapError_toStr(int v, const char **out) __asm__("FUN_08060c40");

extern const char id_error[] __asm__("s_082d5020");
extern const char id_handle[] __asm__("s_082d58ac");

int sDCtrl_BssGapServiceConnected_callDataComposeFunc(void *gcf, void *arg) __asm__("FUN_080b67b8");

int sDCtrl_BssGapServiceConnected_callDataComposeFunc(void *gcf, void *arg)
{
    struct ServiceConnected_req *req = arg;
    int ret = 0;
    const char *error = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (BssGapError_toStr(req->error, &error) != 0
             || GCFStruct_AppendIdentFV(gcf, id_error, error) != 0
             || GCFStruct_AppendIntFV(gcf, id_handle, req->handle) != 0)
        ret = 1;
    return ret;
}
