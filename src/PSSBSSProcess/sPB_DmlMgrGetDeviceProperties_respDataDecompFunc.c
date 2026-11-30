/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PbModelData {
    char manufacturer[0x20];
    char model[0x20];
    int version;
};

struct DmlMgrGetDeviceProperties_resp {
    struct PbModelData *pModelData;
    void *pppServiceList;
    void *pServiceCount;
    int result;
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int DmlMgrResult_fromStr(const char *s, int *out) __asm__("FUN_0805c66c");
int sPB_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, void *pResp)
    __asm__("FUN_0805a504");

extern const char id_result[] __asm__("s_082526d4");
extern const char id_manufacturer[] __asm__("s_08254324");
extern const char id_model[] __asm__("s_08254334");
extern const char id_version[] __asm__("s_0825433c");
extern const char str_vendorUndefined[] __asm__("s_08254344");
extern const char str_modelUndefined[] __asm__("s_0825435c");

int sPB_DmlMgrGetDeviceProperties_respDataDecompFunc(void *gcf, void *pResp)
{
    struct DmlMgrGetDeviceProperties_resp *resp = pResp;
    int ret = 0;
    const char *ident = 0;
    const char *manufacturer = 0;
    const char *model = 0;
    const char *version = 0;
    int ver = 0;

    if (gcf == 0)
        ret = 2;
    else if (pResp == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(gcf, id_result, &ident) != 0)
        ret = 1;
    else if (DmlMgrResult_fromStr(ident, &resp->result) != 0)
        ret = 1;
    else if (resp->result == 0) {
        if (GCFStruct_GetString(gcf, id_manufacturer, &manufacturer) != 0)
            ret = 1;
        else if (StarRec_PAL_strlen(manufacturer) > 31)
            ret = 1;
        else if (GCFStruct_GetString(gcf, id_model, &model) != 0)
            ret = 1;
        else if (StarRec_PAL_strlen(model) > 31)
            ret = 1;
        else if (GCFStruct_GetString(gcf, id_version, &version) != 0)
            ret = 1;
        else {
            StarRec_PAL_strcpy(resp->pModelData->manufacturer, manufacturer);
            StarRec_PAL_strcpy(resp->pModelData->model, model);
            resp->pModelData->version = ver;
        }
    } else {
        StarRec_PAL_strcpy(resp->pModelData->manufacturer, str_vendorUndefined);
        StarRec_PAL_strcpy(resp->pModelData->model, str_modelUndefined);
        resp->pModelData->version = ver;
    }
    return ret;
}
