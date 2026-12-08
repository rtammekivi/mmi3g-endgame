/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccess {
    void *owner;
    void *cfg;
    char pad008[0x16c - 0x008];
    const char *hwInfo;
    const char *hwRevision;
    const char *swRevision;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendStringListFV(void *list, const char *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int ConfigMgr_GetValueStringDef(void *cfg, const char *section, const char *key, const char *def, char **value,
                                unsigned int *len) __asm__("FUN_08048000");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int sNetAccess_SendGCFResp(struct NetAccess *n, void *gcf, const char *name, const char *value) __asm__("FUN_0814bd50");
int sNetAccess_SendVersionResponse(void *handle, void *gcf, const char *result) __asm__("FUN_0814ec28");

extern const char str_resultOk[] __asm__("s_08347ad4");
extern const char hw_001[] __asm__("d_08347ea5+3");
extern const char hw_002[] __asm__("d_08347ea5+7");
extern const char hw_x[] __asm__("d_08347ea5+15");
extern const char msg_svInvalid[] __asm__("s_0834a4e4");
extern const char id_defVersionList[] __asm__("s_0834a518");
extern const char msg_svInitList[] __asm__("s_0834a52c");
extern const char id_nas[] __asm__("s_0834a570");
extern const char ver_nas[] __asm__("s_0834a578");
extern const char msg_svAppend[] __asm__("s_0834a584");
extern const char id_nad[] __asm__("s_0834a5d0");
extern const char key_swRevision[] __asm__("s_0834a5d8");
extern const char ver_default[] __asm__("s_0834a5e4");
extern const char key_hwRevision[] __asm__("s_0834a5ec");
extern const char msg_svConfig[] __asm__("s_0834a5f8");
extern const char ver_02003[] __asm__("s_0834a648");
extern const char msg_svDowngrade[] __asm__("s_0834a650");
extern const char ver_02002[] __asm__("s_0834a690");
extern const char msg_svAppendList[] __asm__("s_0834a698");
extern const char id_naw[] __asm__("s_0834a6dc");
extern const char id_needVersionList[] __asm__("s_0834a6e4");
extern const char msg_svAppendFV[] __asm__("s_0834a6f8");
extern const char id_getversionError[] __asm__("s_0834a738");
extern const char msg_svResp[] __asm__("s_0834a74c");

int sNetAccess_SendVersionResponse(void *handle, void *gcf, const char *result)
{
    struct NetAccess *n;
    int err = 0;
    char *hw = 0;
    unsigned int hwLen = 0;
    char *sw = 0;
    unsigned int swLen = 0;
    void *versions = 0;
    void *list = 0;
    const char *ver;
    int r;

    if (handle == 0)
        err = 1;
    else {
        n = handle;
        if (gcf == 0) {
            CDispatcher_SendError2Router(n->owner, msg_svInvalid);
            err = 1;
        } else if (GCFStruct_InitListFV(&versions, id_defVersionList) != 0
                   || GCFStruct_InitListFV(&list, 0) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_svInitList);
            err = 1;
        } else if (GCFStruct_AppendStringListFV(list, id_nas) != 0
                   || GCFStruct_AppendStringListFV(list, ver_nas) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_svAppend);
            err = 1;
        }
        if (GCFStruct_AppendListFV(versions, list) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_svAppendList);
            err = 1;
        } else if (list = 0, GCFStruct_InitListFV(&list, 0) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_svInitList);
            err = 1;
        } else if (GCFStruct_AppendStringListFV(list, id_nad) != 0) {
            CDispatcher_SendError2Router(n->owner, msg_svAppend);
            err = 1;
        } else {
            if (n->cfg != 0
                && (ConfigMgr_GetValueStringDef(n->cfg, 0, key_swRevision, ver_default, &sw, &swLen) != 0
                    || ConfigMgr_GetValueStringDef(n->cfg, 0, key_hwRevision, hw_001, &hw, &hwLen) != 0)) {
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_svConfig);
            }
            if (StarRec_PAL_strcmp(str_resultOk, result) != 0)
                r = GCFStruct_AppendStringListFV(list, ver_default);
            else if (sw != 0) {
                const char *v = sw;
                if (StarRec_PAL_strcmp(v, ver_02003) == 0 && hw != 0
                    && (StarRec_PAL_strcmp(hw, hw_001) == 0 || StarRec_PAL_strcmp(hw, hw_002) == 0)
                    && n->hwInfo != 0 && StarRec_PAL_strstr(n->hwInfo, hw_x) == 0) {
                    CDispatcher_SendInfo2Router(n->owner, msg_svDowngrade);
                    v = ver_02002;
                }
                r = GCFStruct_AppendStringListFV(list, v);
            } else if (n->swRevision != 0) {
                const char *v = n->swRevision;
                if (StarRec_PAL_strcmp(v, ver_02003) == 0 && n->hwRevision != 0
                    && (StarRec_PAL_strcmp(n->hwRevision, hw_001) == 0
                        || StarRec_PAL_strcmp(n->hwRevision, hw_002) == 0)
                    && n->hwInfo != 0 && StarRec_PAL_strstr(n->hwInfo, hw_x) == 0) {
                    CDispatcher_SendInfo2Router(n->owner, msg_svDowngrade);
                    __asm__ volatile ("");
                    v = ver_02002;
                    __asm__ ("" : : "r" (err));
                    __asm__ ("" : : "r" (err));
                    __asm__ ("" : : "r" (err));
                }
                r = GCFStruct_AppendStringListFV(list, v);
            } else
                r = GCFStruct_AppendStringListFV(list, ver_default);
            if (r != 0) {
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_svAppend);
            }
            if (err == 0) {
                if (GCFStruct_AppendListFV(versions, list) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_svAppendList);
                    err = 1;
                } else if (list = 0, GCFStruct_InitListFV(&list, 0) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_svInitList);
                    err = 1;
                } else if (GCFStruct_AppendStringListFV(list, id_naw) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_svAppend);
                    err = 1;
                } else {
                    if (StarRec_PAL_strcmp(str_resultOk, result) != 0)
                        r = GCFStruct_AppendStringListFV(list, hw_001);
                    else if (hw != 0)
                        r = GCFStruct_AppendStringListFV(list, hw);
                    else if (n->hwRevision != 0)
                        r = GCFStruct_AppendStringListFV(list, n->hwRevision);
                    else
                        r = GCFStruct_AppendStringListFV(list, hw_001);
                    if (r != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_svAppend);
                        err = 1;
                    }
                }
                if (err == 0) {
                    if (GCFStruct_AppendListFV(versions, list) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_svAppendList);
                        err = 1;
                    } else if (GCFStruct_AppendFV(gcf, versions) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_svAppendFV);
                        err = 1;
                    } else {
                        versions = 0;
                        list = 0;
                        if (GCFStruct_InitListFV(&versions, id_needVersionList) != 0
                            || GCFStruct_InitListFV(&list, 0) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_svInitList);
                            err = 1;
                        } else if (GCFStruct_AppendListFV(versions, list) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_svAppendList);
                            err = 1;
                        } else if (GCFStruct_AppendFV(gcf, versions) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_svAppendFV);
                            err = 1;
                        } else if (sNetAccess_SendGCFResp(n, gcf, id_getversionError, result) != 0) {
                            CDispatcher_SendError2Router(n->owner, msg_svResp);
                            err = 1;
                        }
                    }
                }
            }
        }
        if (err != 0) {
            if (list != 0)
                GCFStruct_FreeFV(list);
            if (versions != 0)
                GCFStruct_FreeFV(versions);
            if (gcf != 0)
                GCFStruct_FreeGCFStruct(gcf);
        }
    }
    return err;
}
