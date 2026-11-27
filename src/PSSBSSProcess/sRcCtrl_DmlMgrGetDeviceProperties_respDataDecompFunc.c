/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcModelData {
    char manufacturer[0x20];
    char model[0x20];
    int version;
};

struct DmlMgrGetDeviceProperties_resp {
    struct RcModelData *pRcModelData;
    void *pppServiceList;
    void *pServiceCount;
    int result;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int strtoi(const char *s, int len, int *value) __asm__("strtoi");
int DmlMgrResult_FromString(const char *s, int *value) __asm__("FUN_08102c90");
int sRcCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, struct DmlMgrGetDeviceProperties_resp *resp)
    __asm__("FUN_081200e8");

extern const char id_result[] __asm__("s_0830a6d4");
extern const char id_manufacturer[] __asm__("s_0830d654");
extern const char id_model[] __asm__("s_0830d664");
extern const char id_version[] __asm__("s_0830d66c");

int sRcCtrl_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, struct DmlMgrGetDeviceProperties_resp *resp)
{
    int ret = 0;
    const char *ident = 0;
    const char *manufacturer = 0;
    const char *model = 0;
    const char *version = 0;
    int ver = 0;

    if (gcf == 0)
        ret = 2;
    else if (resp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0
             || DmlMgrResult_FromString(ident, &resp->result) != 0)
        ret = 1;
    else if (resp->result == 0) {
        if (GCFStruct_GetString(gcf, id_manufacturer, &manufacturer) != 0
            || StarRec_PAL_strlen(manufacturer) > 31
            || GCFStruct_GetString(gcf, id_model, &model) != 0
            || StarRec_PAL_strlen(model) > 31
            || GCFStruct_GetString(gcf, id_version, &version) != 0
            || strtoi(version, StarRec_PAL_strlen(version), &ver) == 0)
            ret = 1;
        else {
            StarRec_PAL_strcpy(resp->pRcModelData->manufacturer, manufacturer);
            StarRec_PAL_strcpy(resp->pRcModelData->model, model);
            resp->pRcModelData->version = ver;
        }
    }
    return ret;
}
