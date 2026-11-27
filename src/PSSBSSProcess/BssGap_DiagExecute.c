/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_de_inval[] __asm__("s_0835d6a8");
extern const char s_name_list[] __asm__("s_0835d6e0");
extern const char s_de_init_name[] __asm__("s_0835d6ec");
extern const char s_value_list[] __asm__("s_0835d72c");
extern const char s_de_init_value[] __asm__("s_0835d738");
extern const char s_antenna_status[] __asm__("s_0835d77c");
extern const char s_ok[] __asm__("d_0835d78b+1");
extern const char s_not_connected[] __asm__("s_0835d790");
extern const char s_de_append_name[] __asm__("s_0835d7a0");
extern const char s_shortcut[] __asm__("s_0835d7e8");
extern const char s_de_append_value[] __asm__("s_0835d7f4");
extern const char s_result[] __asm__("s_0835d298");
extern const char s_de_result[] __asm__("s_0835d840");
extern const char s_de_fv_name[] __asm__("s_0835d890");
extern const char s_de_fv_value[] __asm__("s_0835d8d0");
extern const char s_de_send[] __asm__("s_0835d910");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIdentFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendFV(struct Gcf *gcf, void *list) __asm__("FUN_080471ac");
int CDispatcher_SendGCFStruct2Router(void *owner, struct Gcf *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(struct Gcf *gcf) __asm__("FUN_08047c2c");

int BssGap_RespDiagExecute(struct Gcf **gcf, const char *result, unsigned int status) __asm__("FUN_081a9d98");

int BssGap_RespDiagExecute(struct Gcf **gcf, const char *result, unsigned int status)
{
    int ret = 0;
    void *names = 0;
    void *values = 0;
    const char *v;

    if (*gcf == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_de_inval);
    else if (GCFStruct_InitListFV(&names, s_name_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_de_init_name);
    else if (GCFStruct_InitListFV(&values, s_value_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_de_init_value);
    else {
        switch (status) {
        case 0:
            v = 0;
            break;
        case 3:
            if (StringList_Append(names, s_antenna_status) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_name);
            else if (StringList_Append(values, s_ok) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_value);
            break;
        case 2:
            if (StringList_Append(names, s_antenna_status) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_name);
            else if (StringList_Append(values, s_not_connected) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_value);
            break;
        case 1:
            if (StringList_Append(names, s_antenna_status) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_name);
            else if (StringList_Append(values, s_shortcut) != 0)
                CDispatcher_SendError2Router(bssgap.owner, s_de_append_value);
            break;
        }
        if (GCFStruct_AppendIdentFV(*gcf, s_result, result) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_de_result);
        else if (GCFStruct_AppendFV(*gcf, names) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_de_fv_name);
        else if (GCFStruct_AppendFV(*gcf, values) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_de_fv_value);
        else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, *gcf) != 0) {
            GCFStruct_FreeGCFStruct(*gcf);
            *gcf = 0;
            CDispatcher_SendError2Router(bssgap.owner, s_de_send);
        } else {
            *gcf = 0;
            ret = 1;
        }
    }
    return ret;
}

struct BssGapCall {
    struct Gcf *resp;
    void *timer;
};

extern const char s_te_inval[] __asm__("s_0835d950");
extern const char s_GAP_ERROR_TIMEOUT[] __asm__("s_0835d98c");
extern const char s_te_resp[] __asm__("s_0835d9a4");
extern const char s_dd_stop[] __asm__("s_0835d9d4");
extern const char s_dd_resp[] __asm__("s_0835da00");

int BSS_StopTimer(void *timer) __asm__("FUN_081a8f78");

void BssGap_TimeoutDiagExecute(struct BssGapCall *c) __asm__("FUN_081a9f34");
int BssGap_DoneDiagExecute(struct BssGapCall *c, const char *result, unsigned int status) __asm__("FUN_081a9f84");

void BssGap_TimeoutDiagExecute(struct BssGapCall *c)
{
    if (c == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_te_inval);
    else if (!BssGap_RespDiagExecute(&c->resp, s_GAP_ERROR_TIMEOUT, 0))
        CDispatcher_SendError2Router(bssgap.owner, s_te_resp);
}

int BssGap_DoneDiagExecute(struct BssGapCall *c, const char *result, unsigned int status)
{
    int ret = 0;
    if (!BSS_StopTimer(c->timer))
        CDispatcher_SendError2Router(bssgap.owner, s_dd_stop);
    else if (!BssGap_RespDiagExecute(&c->resp, result, status))
        CDispatcher_SendError2Router(bssgap.owner, s_dd_resp);
    else
        ret = 1;
    return ret;
}
