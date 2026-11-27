/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgrGetDeviceProperties_req {
    char *pBTAddress;
    char *pService;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sRcCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, struct DmlMgrGetDeviceProperties_req *arg)
    __asm__("FUN_0812008c");

extern const char id_address[] __asm__("s_0830a854");
extern const char id_service[] __asm__("s_0830a85c");

int sRcCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, struct DmlMgrGetDeviceProperties_req *arg)
{
    register struct DmlMgrGetDeviceProperties_req *req asm("r11") = arg;
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_address, arg->pBTAddress) != 0
             || GCFStruct_AppendStringFV(gcf, id_service, req->pService) != 0)
        ret = 1;
    return ret;
}
