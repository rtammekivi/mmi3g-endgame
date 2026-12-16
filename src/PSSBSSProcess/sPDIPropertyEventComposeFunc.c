/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad4[0x1b0 - 4];
    int (*check)(int what, int arg);
};

struct PDIParamEntry {
    int kind;
    const char *str;
    int len;
    int valid;
};

struct PDIParams {
    unsigned int count;
    struct PDIParamEntry e[1];
};

struct PDIProperty {
    int f0;
    const char *name;
    int type;
    int arg;
    int f10;
    int f14;
    struct PDIParams *params;
};

struct PDIPropertyEvt {
    struct DataAccess *m;
    struct PDIProperty *prop;
    const char *typeStr;
    const char *keyStr;
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, const char *s) __asm__("FUN_08046a3c");
int StringList_Destroy(void *list) __asm__("FUN_080484b4");
int sDA_Expand_PDIProperty_ParamList(struct DataAccess *da, struct PDIProperty *prop, void *list) __asm__("FUN_080bc568");
char *sDA_StrToUpper(char *s, int n) __asm__("FUN_080bc64c");

extern const char id_value[] __asm__("s_082dd1dc");
extern const char msg_initList[] __asm__("s_082dd1e4");
extern const char id_param[] __asm__("s_082dd224");
extern const char id_type[] __asm__("s_082dbbf4");
extern const char msg_appendType[] __asm__("s_082dd22c");
extern const char id_key[] __asm__("s_082dd284");
extern const char msg_appendKey[] __asm__("s_082dd288");
extern const char msg_expand[] __asm__("s_082dd2dc");
extern const char str_empty[] __asm__("s_082dd334");
extern const char msg_appendList[] __asm__("s_082dd338");
extern const char msg_orgName[] __asm__("s_082dd390");
extern const char msg_orgUnit1[] __asm__("s_082dd3cc");
extern const char msg_orgUnit2[] __asm__("s_082dd408");
extern const char msg_orgUnit3[] __asm__("s_082dd444");
extern const char msg_orgUnit4[] __asm__("s_082dd480");
extern const char msg_postOffice[] __asm__("s_082dd4bc");
extern const char msg_extendAdr[] __asm__("s_082dd4f8");
extern const char msg_street[] __asm__("s_082dd534");
extern const char msg_locality[] __asm__("s_082dd56c");
extern const char msg_region[] __asm__("s_082dd5a8");
extern const char msg_postalCode[] __asm__("s_082dd5e0");
extern const char msg_country[] __asm__("s_082dd61c");
extern const char msg_appendFVParam[] __asm__("s_082dd658");
extern const char msg_appendFVValue[] __asm__("s_082dd6a8");
extern const char id_complete[] __asm__("s_082dd6f8");
extern const char msg_appendComplete[] __asm__("s_082dd704");

int sPDIPropertyEventComposeFunc(void *gcf, struct PDIPropertyEvt *e) __asm__("FUN_080bc69c");

int sPDIPropertyEventComposeFunc(void *gcf, struct PDIPropertyEvt *e)
{
    int ret = 0;
    int valid = 0;
    void *valueList = 0;
    void *paramList = 0;
    struct PDIParams *p;
    struct PDIParamEntry *ent;

    if (gcf == 0)
        ret = 2;
    else if (e == 0)
        ret = 2;
    else if (e->m == 0)
        ret = 2;
    else if (e->prop == 0)
        ret = 2;
    else {
        if (GCFStruct_InitListFV(&valueList, id_value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_initList);
        }
        if (GCFStruct_InitListFV(&paramList, id_param) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_initList);
        }
        if (GCFStruct_AppendStringFV(gcf, id_type, e->typeStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendType);
        }
        if (GCFStruct_AppendStringFV(gcf, id_key, e->keyStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendKey);
        }
        if (e->status != 2) {
            if (sDA_Expand_PDIProperty_ParamList(e->m, e->prop, paramList) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(e->m->owner, msg_expand);
            }
            p = e->prop->params;
            ent = p->e;
            switch (e->prop->type) {
            case 0:
                valid = ent[0].valid;
                break;
            case 1:
                valid = ent[0].valid;
                break;
            case 2:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 3:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 4:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 5:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 6: {
                const char *s0 = str_empty;
                const char *s1 = str_empty;
                const char *s2 = str_empty;
                const char *s3 = str_empty;
                const char *s4 = str_empty;
                unsigned int i;
                valid = 1;
                for (i = 0; i < p->count; i++) {
                    switch (ent[i].kind) {
                    case 0: s0 = ent[i].str; break;
                    case 1: s1 = ent[i].str; break;
                    case 2: s2 = ent[i].str; break;
                    case 3: s3 = ent[i].str; break;
                    case 4: s4 = ent[i].str; break;
                    }
                    if (ent[i].valid == 0)
                        valid = 0;
                }
                if (StringList_Append(valueList, s0) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                if (StringList_Append(valueList, s1) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                if (StringList_Append(valueList, s2) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                if (StringList_Append(valueList, s3) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                if (StringList_Append(valueList, s4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            }
            case 7:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 8:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 9:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 10:
                valid = ent[0].valid;
                if (ent[0].str != 0 && ent[0].len > 0)
                    sDA_StrToUpper((char *)ent[0].str, ent[0].len);
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 11:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 12:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 13:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 14:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 15: {
                const char *s0 = str_empty;
                const char *s1 = str_empty;
                const char *s2 = str_empty;
                const char *s3 = str_empty;
                const char *s4 = str_empty;
                unsigned int i;
                valid = 1;
                for (i = 0; i < p->count; i++) {
                    switch (ent[i].kind) {
                    case 12: s0 = ent[i].str; break;
                    case 13: s1 = ent[i].str; break;
                    case 14: s2 = ent[i].str; break;
                    case 15: s3 = ent[i].str; break;
                    case 16: s4 = ent[i].str; break;
                    }
                    if (ent[i].valid == 0)
                        valid = 0;
                }
                if (StringList_Append(valueList, s0) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_orgName);
                }
                if (StringList_Append(valueList, s1) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_orgUnit1);
                }
                if (StringList_Append(valueList, s2) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_orgUnit2);
                }
                if (StringList_Append(valueList, s3) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_orgUnit3);
                }
                if (StringList_Append(valueList, s4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_orgUnit4);
                }
                break;
            }
            case 16: {
                const char *s0 = str_empty;
                const char *s1 = str_empty;
                const char *s2 = str_empty;
                const char *s3 = str_empty;
                const char *s4 = str_empty;
                const char *s5 = str_empty;
                const char *s6 = str_empty;
                unsigned int i;
                valid = 1;
                for (i = 0; i < p->count; i++) {
                    switch (ent[i].kind) {
                    case 5: s0 = ent[i].str; break;
                    case 6: s1 = ent[i].str; break;
                    case 7: s2 = ent[i].str; break;
                    case 8: s3 = ent[i].str; break;
                    case 9: s4 = ent[i].str; break;
                    case 10: s5 = ent[i].str; break;
                    case 11: s6 = ent[i].str; break;
                    }
                    if (ent[i].valid == 0)
                        valid = 0;
                }
                if (StringList_Append(valueList, s0) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_postOffice);
                }
                if (StringList_Append(valueList, s1) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_extendAdr);
                }
                if (StringList_Append(valueList, s2) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_street);
                }
                if (StringList_Append(valueList, s3) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_locality);
                }
                if (StringList_Append(valueList, s4) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_region);
                }
                if (StringList_Append(valueList, s5) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_postalCode);
                }
                if (StringList_Append(valueList, s6) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_country);
                }
                break;
            }
            case 17:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 18:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 19:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 20:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 21:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 22:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 23:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 24:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 25:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 26:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 27:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 28:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 29:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 30: {
                int skip = 0;
                if (e->m->check != 0) {
                    if (e->m->check(0x44, e->prop->arg) == 1 || e->m->check(0x45, e->prop->arg) == 1
                        || e->m->check(0x46, e->prop->arg) == 1)
                        skip = 1;
                    if (e->m->check(0x53, e->prop->arg) == 1)
                        skip = 0;
                }
                if (skip != 1) {
                    const char *s0 = str_empty;
                    const char *s1 = str_empty;
                    const char *s2 = str_empty;
                    const char *s3 = str_empty;
                    const char *s4 = str_empty;
                    unsigned int i;
                    valid = 1;
                    for (i = 0; i < p->count; i++) {
                        switch (ent[i].kind) {
                        case 0: s0 = ent[i].str; break;
                        case 1: s1 = ent[i].str; break;
                        case 2: s2 = ent[i].str; break;
                        case 3: s3 = ent[i].str; break;
                        case 4: s4 = ent[i].str; break;
                        }
                        if (ent[i].valid == 0)
                            valid = 0;
                    }
                    if (StringList_Append(valueList, s0) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                    if (StringList_Append(valueList, s1) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                    if (StringList_Append(valueList, s2) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                    if (StringList_Append(valueList, s3) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                    if (StringList_Append(valueList, s4) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                } else {
                    valid = ent[0].valid;
                    if (StringList_Append(valueList, ent[0].str) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                    }
                }
                break;
            }
            case 31:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 32:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 33:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 34:
                valid = ent[0].valid;
                if (ent[0].str != 0 && ent[0].len > 0)
                    sDA_StrToUpper((char *)ent[0].str, ent[0].len);
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 35:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 36:
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            case 37:
                if (StringList_Append(valueList, e->prop->name) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                valid = ent[0].valid;
                if (StringList_Append(valueList, ent[0].str) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(e->m->owner, msg_appendList);
                }
                break;
            default:
                break;
            }
        } else
            valid = 1;
        if (GCFStruct_AppendFV(gcf, paramList) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendFVParam);
            StringList_Destroy(paramList);
        }
        if (GCFStruct_AppendFV(gcf, valueList) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendFVValue);
            StringList_Destroy(valueList);
        }
        if (GCFStruct_AppendIntFV(gcf, id_complete, valid) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendComplete);
        }
    }
    return ret;
}
