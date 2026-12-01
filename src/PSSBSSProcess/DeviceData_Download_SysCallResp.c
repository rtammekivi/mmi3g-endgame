/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
};

int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int DdStorageInfo_toStr(int v, const char **out) __asm__("FUN_08089da0");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");

extern const char s_DD_RESULT_SYSTEM_ERROR[] __asm__("s_0829bce8");
extern const char s_storage_type_info[] __asm__("s_0829ce30");
extern const char s_download_service[] __asm__("s_0829cea8");
extern const char s_result[] __asm__("s_0829bd9c");
extern const char msg_noGcf[] __asm__("s_0829cd98");
extern const char msg_result[] __asm__("s_0829cde0");
extern const char msg_initStorage[] __asm__("s_0829ce44");
extern const char msg_initService[] __asm__("s_0829cebc");
extern const char msg_storageToStr[] __asm__("s_0829cf1c");
extern const char msg_appendList[] __asm__("s_0829cf78");
extern const char msg_append[] __asm__("s_0829cfd0");
extern const char msg_protocolToStr[] __asm__("s_0829d020");
extern const char msg_appendResult[] __asm__("s_0829d070");
extern const char msg_send[] __asm__("s_0829d0cc");

int DeviceData_Download_SysCallResp(struct DeviceData *dd, void *gcf, int result, int *storages, int *protocols,
                                    int count) __asm__("FUN_0808aecc");

int DeviceData_Download_SysCallResp(struct DeviceData *dd, void *gcf, int result, int *storages, int *const protocols,
                                    const int count)
{
    int ret = 0;
    const char *str = 0;
    const char *resStr = s_DD_RESULT_SYSTEM_ERROR;
    void *storageList = 0;
    void *serviceList = 0;
    int i;

    if (dd == 0)
        ret = 1;
    else if (gcf == 0) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_noGcf);
    } else {
    if (DdResult_toStr(result, &resStr) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_result);
    else if (GCFStruct_InitListFV(&storageList, s_storage_type_info) != 0) {
        resStr = s_DD_RESULT_SYSTEM_ERROR;
        CDispatcher_SendError2Router(dd->owner, msg_initStorage);
    } else if (GCFStruct_InitListFV(&serviceList, s_download_service) != 0) {
        resStr = s_DD_RESULT_SYSTEM_ERROR;
        CDispatcher_SendError2Router(dd->owner, msg_initService);
    } else {
        if (storages != 0)
            for (i = 0; !ret & (i < count); i++) {
                if (DdStorageInfo_toStr(storages[i], &str) == 1) {
                    ret = 1;
                    resStr = s_DD_RESULT_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(dd->owner, msg_storageToStr);
                } else if (GCFStruct_AppendIdentListFV(storageList, str) != 0) {
                    resStr = s_DD_RESULT_SYSTEM_ERROR;
                    ret = 1;
                    CDispatcher_SendError2Router(dd->owner, msg_appendList);
                }
            }
        if (GCFStruct_AppendFV(gcf, storageList) != 0) {
            ret = 1;
            GCFStruct_FreeFV(storageList);
            resStr = s_DD_RESULT_SYSTEM_ERROR;
            CDispatcher_SendError2Router(dd->owner, msg_append);
        }
        if (protocols != 0)
            for (i = 0; !ret & (i < count); i++) {
                if (Protocol_toStr(protocols[i], &str) == 1) {
                    ret = 1;
                    resStr = s_DD_RESULT_SYSTEM_ERROR;
                    CDispatcher_SendError2Router(dd->owner, msg_protocolToStr);
                } else if (GCFStruct_AppendIdentListFV(serviceList, str) != 0) {
                    resStr = s_DD_RESULT_SYSTEM_ERROR;
                    ret = 1;
                    CDispatcher_SendError2Router(dd->owner, msg_appendList);
                }
            }
        if (GCFStruct_AppendFV(gcf, serviceList) != 0) {
            GCFStruct_FreeFV(serviceList);
            resStr = s_DD_RESULT_SYSTEM_ERROR;
            CDispatcher_SendError2Router(dd->owner, msg_append);
        }
    }
    if (GCFStruct_AppendIdentFV(gcf, s_result, resStr) != 0)
        CDispatcher_SendError2Router(dd->owner, msg_appendResult);
    ret = 0;
    if (CDispatcher_SendGCFStruct2Router(dd->owner, gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(dd->owner, msg_send);
    }
    }
    __asm__ volatile ("" : : "r"(ret));
    return ret;
}
