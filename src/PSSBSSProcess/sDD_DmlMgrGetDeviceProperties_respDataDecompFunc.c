/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DmlModelData {
    char vendor[32];
    char model[32];
    int version;
};

struct DmlProps_resp {
    struct DmlModelData *modelData;
    int f4;
    int f8;
    int result;
};

int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int DmlMgrResult_fromStr(const char *s, int *out) __asm__("FUN_08089ca4");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");

extern const char key_result[] __asm__("s_08291108");
extern const char key_manufacturer[] __asm__("s_082933dc");
extern const char key_model[] __asm__("s_082933ec");
extern const char key_version[] __asm__("s_082933f4");
extern const char str_vendorUndefined[] __asm__("s_082933fc");
extern const char str_modelUndefined[] __asm__("s_08293414");

int sDD_DmlMgrGetDeviceProperties_respDataDecompFunc(void *pRespGCFStruct, struct DmlProps_resp *pData) __asm__("FUN_08085c54");

int sDD_DmlMgrGetDeviceProperties_respDataDecompFunc(void *pRespGCFStruct, struct DmlProps_resp *pData)
{
    struct DmlModelData **ppModel = &pData->modelData;
    int ret = 0;
    const char *result = 0;
    char *manufacturer = 0;
    char *model = 0;
    char *version = 0;

    if (pRespGCFStruct == 0)
        ret = 2;
    else if (pData == 0)
        ret = 2;
    else if (GCFStruct_GetIdentifier(pRespGCFStruct, key_result, &result) != 0)
        ret = 1;
    else if (DmlMgrResult_fromStr(result, &pData->result) != 0)
        ret = 1;
    else if (pData->result == 0) {
        if (GCFStruct_GetString(pRespGCFStruct, key_manufacturer, &manufacturer) != 0
            || StarRec_PAL_strlen(manufacturer) > 31
            || GCFStruct_GetString(pRespGCFStruct, key_model, &model) != 0
            || StarRec_PAL_strlen(model) > 31
            || GCFStruct_GetString(pRespGCFStruct, key_version, &version) != 0)
            ret = 1;
        else {
            { register int k __asm__ ("r10"); __asm__ ("" : "=r" (k)); __asm__ ("" : : "r" (k)); }
            StarRec_PAL_strcpy((*ppModel)->vendor, manufacturer);
            StarRec_PAL_strcpy((*ppModel)->model, model);
            (*ppModel)->version = 0;
        }
    } else {
        StarRec_PAL_strcpy((*ppModel)->vendor, str_vendorUndefined);
        StarRec_PAL_strcpy((*ppModel)->model, str_modelUndefined);
        (*ppModel)->version = ret;
    }
    return ret;
}
