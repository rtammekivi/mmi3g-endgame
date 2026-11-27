/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BSSSPPDisconnect_req {
    char *address;
    int handle;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sRcCtrl_BSSSPPDisconnect_callDataComposeFunc(void *gcf, struct BSSSPPDisconnect_req *req) __asm__("FUN_0811ef38");

extern const char id_handle[] __asm__("s_0830a9f4");
extern const char id_address[] __asm__("s_0830a854");

int sRcCtrl_BSSSPPDisconnect_callDataComposeFunc(void *gcf, struct BSSSPPDisconnect_req *arg)
{
    register struct BSSSPPDisconnect_req *req asm ("r10") = arg;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_handle, arg->handle) != 0
             || GCFStruct_AppendStringFV(gcf, id_address, req->address) != 0)
        ret = 1;
    return ret;
}
