/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0x38 - 0x04];
    void *eventDestination;
    char pad3c[0x64 - 0x3c];
    char enabled[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(void *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringFV(void *gcf, const char *key, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *fv) __asm__("FUN_080484b4");
int GCFStruct_AppendIntFV(void *gcf, const char *key, int value) __asm__("FUN_080470b0");
int VCardToken_toStr(int v, const char **out) __asm__("FUN_080626fc");
int VCardProperty_toStr(int v, const char **out) __asm__("FUN_08062718");
int DA_Append_PBCategory_ParamList(struct DataAccess *da, int token, int type, char *entry, void *gcf)
    __asm__("FUN_080696b8");

extern const char ev_deviceData[] __asm__("s_0826d23c");
extern const char key_value[] __asm__("s_0826d2a0");
extern const char key_type[] __asm__("s_0826d2f0");
extern const char key_key[] __asm__("d_0826d3bc");
extern const char key_complete[] __asm__("s_0826d354");
extern const char str_empty[] __asm__("d_0826ce76+2");
extern const char msg_noDest[] __asm__("s_0826db88");
extern const char msg_type[] __asm__("s_0826dbcc");
extern const char msg_key[] __asm__("s_0826dc28");
extern const char msg_create[] __asm__("s_0826dc84");
extern const char msg_initList[] __asm__("s_0826dccc");
extern const char msg_appendType[] __asm__("s_0826dd14");
extern const char msg_appendKey[] __asm__("s_0826dd70");
extern const char msg_category[] __asm__("s_0826ddcc");
extern const char msg_appendList[] __asm__("s_0826de28");
extern const char msg_appendValue[] __asm__("s_0826de84");
extern const char msg_complete[] __asm__("s_0826dedc");
extern const char msg_send[] __asm__("s_0826df38");

int DataAccess_DeviceData_PBEntryEvent(struct DataAccess *m, int type, int token, int prop, int complete, int unused,
                                       char *entry) __asm__("FUN_080697ec");

int DataAccess_DeviceData_PBEntryEvent(struct DataAccess *m, int type, int token, int prop, int complete, int unused,
                                       char *entry)
{
    int ret = 0;
    void *gcf = 0;
    void *list = 0;
    const char *typeStr = 0;
    const char *keyStr = 0;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDestination == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noDest);
    } else if (VCardToken_toStr(token, &typeStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_type);
    } else if (VCardProperty_toStr(prop, &keyStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_key);
    } else if (m->enabled[prop] != 0) {
        if (GCFStruct_CreateEvnt(m->eventDestination, ev_deviceData, &gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_create);
        } else {
            if (GCFStruct_InitListFV(&list, key_value) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_initList);
            }
            if (GCFStruct_AppendStringFV(gcf, key_type, typeStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendType);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (GCFStruct_AppendStringFV(gcf, key_key, keyStr) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendKey);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (DA_Append_PBCategory_ParamList(m, token, type, entry, gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_category);
            }
            if (entry != 0) {
                switch (prop) {
                case 3:
                    if (GCFStruct_AppendStringListFV(list, entry) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, str_empty) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, str_empty) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, str_empty) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    if (GCFStruct_AppendStringListFV(list, str_empty) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    break;
                case 5:
                    if (GCFStruct_AppendStringListFV(list, entry + 0x101) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_appendList);
                    }
                    break;
                }
            }
            if (GCFStruct_AppendFV(gcf, list) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_appendValue);
                GCFStruct_FreeFV(list);
            }
            if (GCFStruct_AppendIntFV(gcf, key_complete, complete) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_complete);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_send);
                GCFStruct_FreeGCFStruct(gcf);
            }
        }
    }
    return ret;
}
