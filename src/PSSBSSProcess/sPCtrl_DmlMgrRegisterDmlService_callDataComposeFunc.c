/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlMgrRegisterDmlService_req {
    char *pBTAddress;
    char *pService;
    char *pSysCall;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int PCtrl_ResultToValue(const char *name, int *out) __asm__("FUN_08149764");
int sPCtrl_DmlMgrRegisterDmlService_callDataComposeFunc(void *gcf, struct DmlMgrRegisterDmlService_req *req)
    __asm__("FUN_08146d7c");
int sPCtrl_DmlMgrRegisterDmlService_respDataDecompFunc(void *gcf, int *resp) __asm__("FUN_08146de8");

extern const char id_address[] __asm__("s_0833aed8");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char id_syscall[] __asm__("s_0833e77c");
extern const char id_result[] __asm__("s_0833b794");

int sPCtrl_DmlMgrRegisterDmlService_callDataComposeFunc(void *gcf, struct DmlMgrRegisterDmlService_req *arg)
{
    register struct DmlMgrRegisterDmlService_req *req asm("r8") = arg;
    int ret = 0;
    int busy;

    asm ("" : "=r" (busy));
    if (gcf == 0)
        ret = 2;
    else if (req == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_address, req->pBTAddress) != 0
             || GCFStruct_AppendStringFV(gcf, id_service, req->pService) != 0
             || GCFStruct_AppendStringFV(gcf, id_syscall, req->pSysCall) != 0)
        ret = 1;
    asm volatile ("" : : "r" (busy));
    return ret;
}

int sPCtrl_DmlMgrRegisterDmlService_respDataDecompFunc(void *gcf, int *resp)
{
    int ret = 0;
    const char *result = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &result) != 0
             || PCtrl_ResultToValue(result, resp) != 0)
        ret = 1;
    return ret;
}
