/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct TTYdev_ConnectServiceReq {
    const char *instance;
    const char *service;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sTTYdev_ConnectService_callDataComposeFunc(void *gcf, struct TTYdev_ConnectServiceReq *req) __asm__("FUN_0815f57c");

extern const char str_instance[] __asm__("s_083514b8");
extern const char str_service[] __asm__("s_083514c4");

int sTTYdev_ConnectService_callDataComposeFunc(void *gcf, struct TTYdev_ConnectServiceReq *req)
{
    if (GCFStruct_AppendStringFV(gcf, str_instance, req->instance) != 0)
        return 1;
    if (GCFStruct_AppendStringFV(gcf, str_service, req->service) != 0)
        return 1;
    return 0;
}
