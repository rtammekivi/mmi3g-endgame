/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad4[0x1ac - 4];
    void (*getPropertyParam)(int prop, const char **param);
};

struct PDIPropertyParam {
    int f0;
    int f4;
    int f8;
    int *List;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int sDA_Expand_PDIProperty_ParamList(struct DataAccess *da, struct PDIPropertyParam *pPropertyParam,
                                     void *pFVParamList) __asm__("FUN_080bc568");

extern const char msg_badResponse[] __asm__("s_082dd100");
extern const char msg_badParamList[] __asm__("s_082dd144");
extern const char msg_badList[] __asm__("s_082dd18c");

int sDA_Expand_PDIProperty_ParamList(struct DataAccess *da, struct PDIPropertyParam *pPropertyParam,
                                     void *pFVParamList)
{
    int ret = 0;
    const char *param = 0;
    unsigned int i = 0;
    int prop;

    if (da == 0)
        ret = 1;
    else if (da->owner == 0)
        ret = 1;
    else if (pPropertyParam == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badResponse);
    } else if (pFVParamList == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badParamList);
    } else if (pPropertyParam->List == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_badList);
    } else {
        for (; pPropertyParam->List[i] != -1 && i < 10; i++) {
            param = 0;
            prop = pPropertyParam->List[i];
            if ((unsigned int)(prop - 6) > 11 && da->getPropertyParam != 0)
                da->getPropertyParam(prop, &param);
            if (param != 0 && StringList_Append(pFVParamList, param) != 0)
                ret = 1;
        }
    }
    return ret;
}
