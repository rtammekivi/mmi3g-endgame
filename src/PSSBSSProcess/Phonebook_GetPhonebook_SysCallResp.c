/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0xa8 - 0x04];
    int tagBase;
};

extern const char msg_invalidReq[] __asm__("s_0825bf54");
extern const char msg_resultString[] __asm__("s_0825bfa0");
extern const char id_id[] __asm__("d_0825bff7+1");
extern const char msg_initId[] __asm__("s_0825bffc");
extern const char id_index[] __asm__("s_0825c050");
extern const char msg_initIndex[] __asm__("s_0825c058");
extern const char id_name[] __asm__("s_0825c0b0");
extern const char msg_initName[] __asm__("s_0825c0b8");
extern const char id_number[] __asm__("s_0825c110");
extern const char msg_initNumber[] __asm__("s_0825c118");
extern const char id_category[] __asm__("s_0825c170");
extern const char msg_initCategory[] __asm__("s_0825c17c");
extern const char id_numberType[] __asm__("s_0825c1d8");
extern const char msg_initNumberType[] __asm__("s_0825c1e4");
extern const char id_sound[] __asm__("s_0825c244");
extern const char msg_initSound[] __asm__("s_0825c24c");
extern const char id_class[] __asm__("s_0825c2a4");
extern const char msg_initClass[] __asm__("s_0825c2ac");
extern const char id_tag[] __asm__("d_0825c303+1");
extern const char msg_initTag[] __asm__("s_0825c308");
extern const char id_motherTag[] __asm__("s_0825c360");
extern const char msg_initMotherTag[] __asm__("s_0825c36c");
extern const char msg_invalidValues[] __asm__("s_0825c3c8");
extern const char msg_numItems[] __asm__("s_0825c410");
extern const char msg_notMultiple[] __asm__("s_0825c468");
extern const char msg_getIntId[] __asm__("s_0825c4f4");
extern const char msg_appendInt[] __asm__("s_0825c560");
extern const char msg_getIntIndex[] __asm__("s_0825c5b8");
extern const char msg_get[] __asm__("s_0825c61c");
extern const char msg_appendString[] __asm__("s_0825c66c");
extern const char msg_appendIdent[] __asm__("s_0825c6c8");
extern const char msg_getInt[] __asm__("s_0825c724");
extern const char msg_classString[] __asm__("s_0825c77c");
extern const char msg_appendFV[] __asm__("s_0825c7d0");
extern const char str_systemError[] __asm__("s_0825a404");
extern const char id_result[] __asm__("s_0825a4b4");
extern const char msg_appendResult[] __asm__("s_0825c820");
extern const char msg_sendFailed[] __asm__("s_0825c87c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, int idx, int *v) __asm__("FUN_08046df4");
int GCFStrArray_GetString(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int PbResult_toStr(int result, const char **out) __asm__("FUN_0805c490");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_0805c714");

int Phonebook_GetPhonebook_SysCallResp(struct Phonebook *pb, void *req, int page, void *values, int result)
    __asm__("FUN_0805dc14");

int Phonebook_GetPhonebook_SysCallResp(struct Phonebook *const pb, void *const req, const int page, void *const values,
                                       const int result)
{
    _Bool ret = 0;
    unsigned int i = 0;
    const char *resultStr = 0;
    void *id = 0;
    void *index = 0;
    void *name = 0;
    void *number = 0;
    void *category = 0;
    void *numberType = 0;
    void *sound = 0;
    void *vclass = 0;
    void *tag = 0;
    void *motherTag = 0;
    char *str = 0;
    unsigned int count = 0;
    int val = 0;
    int offset;

    if (pb == 0)
        ret = 1;
    else if (req == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pb->owner, msg_invalidReq);
    } else {
        if (PbResult_toStr(result, &resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_resultString);
        } else if (GCFStruct_InitListFV(&id, id_id) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initId);
        } else if (GCFStruct_InitListFV(&index, id_index) != 0) {
            ret = 1;
            GCFStruct_FreeFV(id);
            CDispatcher_SendError2Router(pb->owner, msg_initIndex);
        } else if (GCFStruct_InitListFV(&name, id_name) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initName);
        } else if (GCFStruct_InitListFV(&number, id_number) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initNumber);
        } else if (GCFStruct_InitListFV(&category, id_category) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initCategory);
        } else if (GCFStruct_InitListFV(&numberType, id_numberType) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            GCFStruct_FreeFV(category);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initNumberType);
        } else if (GCFStruct_InitListFV(&sound, id_sound) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            GCFStruct_FreeFV(category);
            GCFStruct_FreeFV(numberType);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initSound);
        } else if (GCFStruct_InitListFV(&vclass, id_class) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            GCFStruct_FreeFV(category);
            GCFStruct_FreeFV(numberType);
            GCFStruct_FreeFV(sound);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initClass);
        } else if (GCFStruct_InitListFV(&tag, id_tag) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            GCFStruct_FreeFV(category);
            GCFStruct_FreeFV(numberType);
            GCFStruct_FreeFV(sound);
            GCFStruct_FreeFV(vclass);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initTag);
        } else if (GCFStruct_InitListFV(&motherTag, id_motherTag) != 0) {
            GCFStruct_FreeFV(id);
            GCFStruct_FreeFV(index);
            GCFStruct_FreeFV(name);
            GCFStruct_FreeFV(number);
            GCFStruct_FreeFV(category);
            GCFStruct_FreeFV(numberType);
            GCFStruct_FreeFV(sound);
            GCFStruct_FreeFV(vclass);
            GCFStruct_FreeFV(tag);
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_initMotherTag);
        } else {
            offset = page * pb->tagBase;
            if (result == 1) {
                if (values == 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pb->owner, msg_invalidValues);
                } else if (GCFStrArray_GetNumOfItems(values, &count) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(pb->owner, msg_numItems);
                } else {
                    if (count % 10 != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(pb->owner, msg_notMultiple);
                    }
                    for (; !ret & (i < count); i++) {
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getIntId);
                        } else if (GCFStruct_AppendIntListFV(id, val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendInt);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getIntIndex);
                        } else if (GCFStruct_AppendIntListFV(index, val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendInt);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetString(values, i, &str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_get);
                        } else if (StringList_Append(name, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendString);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetString(values, i, &str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_get);
                        } else if (StringList_Append(number, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendString);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetString(values, i, &str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_get);
                        } else if (GCFStruct_AppendIdentListFV(category, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIdent);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getInt);
                        } else if (GCFStruct_AppendIntListFV(numberType, val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendInt);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getInt);
                        } else if (VCardClass_toStr(val, (const char **)&str) == 1) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_classString);
                        } else if (GCFStruct_AppendIdentListFV(vclass, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendIdent);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetString(values, i, &str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_get);
                        } else if (StringList_Append(sound, str) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendString);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getInt);
                        } else if (GCFStruct_AppendIntListFV(tag, offset + val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendInt);
                        }
                        if (ret)
                            continue;
                        i++;
                        if (GCFStrArray_GetAsInteger(values, i, &val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_getInt);
                        } else if (GCFStruct_AppendIntListFV(motherTag, offset + val) != 0) {
                            ret = 1;
                            CDispatcher_SendError2Router(pb->owner, msg_appendInt);
                        }
                    }
                }
            }
            if (GCFStruct_AppendFV(req, id) != 0 || GCFStruct_AppendFV(req, index) != 0
                || GCFStruct_AppendFV(req, name) != 0 || GCFStruct_AppendFV(req, number) != 0
                || GCFStruct_AppendFV(req, category) != 0 || GCFStruct_AppendFV(req, numberType) != 0
                || GCFStruct_AppendFV(req, sound) != 0 || GCFStruct_AppendFV(req, vclass) != 0
                || GCFStruct_AppendFV(req, tag) != 0 || GCFStruct_AppendFV(req, motherTag) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(pb->owner, msg_appendFV);
            }
        }
        if (ret == 1)
            resultStr = str_systemError;
        if (GCFStruct_AppendIdentFV(req, id_result, resultStr) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_appendResult);
        } else if (CDispatcher_SendGCFStruct2Router(pb->owner, req) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_sendFailed);
        } else
            ret = 0;
    }
    return ret;
}
