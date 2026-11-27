/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneModelData {
    char manufacturer[0x20];
    char model[0x20];
    char version[0x20];
};

struct DmlMgrGetDeviceProperties_req {
    char *pBTAddress;
    char *pService;
};

struct DmlMgrGetDeviceProperties_resp {
    struct PhoneModelData *pPhoneModelData;
    void *pppServiceList;
    void *pServiceCount;
    int result;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int PCtrl_ResultToValue(const char *name, int *out) __asm__("FUN_08149764");
int sPCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, struct DmlMgrGetDeviceProperties_req *req)
    __asm__("FUN_08146f60");
int sPCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, struct DmlMgrGetDeviceProperties_resp *resp)
    __asm__("FUN_08146fbc");

extern const char id_address[] __asm__("s_0833aed8");
extern const char id_service[] __asm__("s_0833e3a0");
extern const char id_result[] __asm__("s_0833b794");
extern const char id_manufacturer[] __asm__("s_0833ea34");
extern const char id_model[] __asm__("s_0833bd9c");
extern const char id_version[] __asm__("s_0833be08");

int sPCtrl_DmlMgrGetDeviceProperties_callDataComposeFunc(void *gcf, struct DmlMgrGetDeviceProperties_req *arg)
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

int sPCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, struct DmlMgrGetDeviceProperties_resp *arg)
{
    register struct DmlMgrGetDeviceProperties_resp *resp asm("r10") = arg;
    int ret = 0;
    const char *ident = 0;
    const char *manufacturer = 0;
    const char *model = 0;
    const char *version = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0
             || PCtrl_ResultToValue(ident, &resp->result) != 0)
        ret = 1;
    else if (resp->result == 0) {
        if (GCFStruct_GetString(gcf, id_manufacturer, &manufacturer) != 0
            || StarRec_PAL_strlen(manufacturer) > 31
            || GCFStruct_GetString(gcf, id_model, &model) != 0
            || StarRec_PAL_strlen(model) > 31
            || GCFStruct_GetString(gcf, id_version, &version) != 0
            || StarRec_PAL_strlen(version) > 31)
            ret = 1;
        else {
            StarRec_PAL_strcpy(resp->pPhoneModelData->manufacturer, manufacturer);
            StarRec_PAL_strcpy(resp->pPhoneModelData->model, model);
            StarRec_PAL_strcpy(resp->pPhoneModelData->version, version);
        }
    }
    return ret;
}
