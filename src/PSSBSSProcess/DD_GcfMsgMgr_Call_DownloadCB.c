/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum StorageInfo { STORAGE_INFO_0 };

struct DD {
    void *owner;
    char pad004[0x020 - 0x004];
    void *shm;
    char pad024[0x028 - 0x024];
    void *db;
    char pad02c[0x030 - 0x02c];
    int devGroup;
    char pad034[0x07c - 0x034];
    int simState;
    char pad080[0x090 - 0x080];
    char address[0x0a4 - 0x090];
    char vendor[0x0e8 - 0x0a4];
    int numServices;
    char pad0ec[0x0f0 - 0x0ec];
    char imei[64];
    char simId[64];
    char imsi[64];
    char pad1b0[0x418 - 0x1b0];
    int contactsRead;
    int contactsSkipped;
    int limited;
    int contactsAvailable;
    char pad428[0x598 - 0x428];
    void *serviceList;
    char pad59c[0x688 - 0x59c];
    int *services;
    char pad68c[0x6ec - 0x68c];
    int fallback;
};

struct DD_downloadCall {
    struct DD *m;
    void *resp;
    int *storages;
    int count;
};

struct OA_Device {
    int id;
    int f4;
    char name[64];
    char timestamp[20];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStrArray_RemoveAll(void *a) __asm__("FUN_080473dc");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int SharedMemAccess_Set(void *shm, int *value) __asm__("FUN_0805c884");
int ObjectAccessCore_Device_Add(void *db, int group, struct OA_Device *dev) __asm__("FUN_08074674");
int ObjectAccessCore_Device_Delete(void *db, int id) __asm__("FUN_08074b0c");
int ObjectAccessCore_DevProp_Set(void *db, int device, const char *name, const char *value) __asm__("FUN_08074df4");
int ObjectAccessCore_Begin(void *db, const char *name) __asm__("FUN_08079ec4");
int ObjectAccessCore_Commit(void *db, const char *name) __asm__("FUN_08079f1c");
int ObjectAccessCore_Rollback(void *db, const char *name) __asm__("FUN_08079f9c");
int ObjectAccessCore_GetError(void *db, const char **out) __asm__("FUN_0807a01c");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DeviceData_GetBreakDownload(struct DD *m) __asm__("FUN_0807be2c");
int sDeviceData_GetDeviceID(struct DD *m, int storage, unsigned int switched, int *id) __asm__("FUN_0807c3dc");
int sDeviceData_DevicePropertyAdd(struct DD *m, int deviceId, const char *name, const char *value, int simuCS)
    __asm__("FUN_0807cf84");
int sDeviceData_SetDeviceName(struct DD *m, unsigned int len, char *name) __asm__("FUN_0807e0d0");
int sDeviceData_CalculataContactsAvailable(struct DD *m, int storage, int *pAvailable) __asm__("FUN_0807f818");
int sDeviceData_CalcStorageInfoAndServiceType(struct DD *m, int *results, enum StorageInfo *storageInfo,
                                              int *serviceType) __asm__("FUN_08080310");
int sDeviceData_ProcessDownload(struct DD *m, int storage, int phone, int *pResults) __asm__("FUN_08081380");
int DD_BssGapServiceListGet_Call(struct DD *m, const char *address, void *serviceList) __asm__("FUN_080897f8");
int DdResult_toStr(int result, const char **out) __asm__("FUN_08089b00");
int DdStorage_toStr(int v, const char **out) __asm__("FUN_08089b70");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");
int DeviceData_Common_SysCallResp(struct DD *m, void *resp, const char *ident, const char *value) __asm__("FUN_0808a3b8");
int DeviceData_Download_SysCallResp(struct DD *m, void *resp, int result, enum StorageInfo *storageInfo,
                                    int *serviceType, int count) __asm__("FUN_0808aecc");

extern const char str_empty[] __asm__("d_08288af3+1");
extern const char str_noAddress[] __asm__("s_08288634");
extern const char id_result[] __asm__("s_08288824");
extern const char str_aborted[] __asm__("s_08288880");
extern const char key_simId[] __asm__("s_082893e0");
extern const char key_imsi[] __asm__("s_08289480");
extern const char key_btAddr[] __asm__("s_08289520");
extern const char key_imei[] __asm__("s_08289528");
extern const char key_storage[] __asm__("s_0828974c");
extern const char key_switched[] __asm__("s_082897f0");
extern const char key_hashcode[] __asm__("s_0828b7f0");
extern const char key_callstackOrder[] __asm__("s_0828b7fc");
extern const char msg_noTypeList[] __asm__("s_0828fe44");
extern const char msg_simNotReady[] __asm__("s_0828fe84");
extern const char msg_notOpen[] __asm__("s_0828fef0");
extern const char msg_removeAll[] __asm__("s_0828ff40");
extern const char msg_serviceList[] __asm__("s_0828ff88");
extern const char msg_calloc1[] __asm__("s_0828ffd8");
extern const char msg_calloc2[] __asm__("s_0829001c");
extern const char msg_calloc3[] __asm__("s_08290060");
extern const char msg_loopNotOpen[] __asm__("s_082900b4");
extern const char msg_break[] __asm__("s_082900ec");
extern const char msg_sharedMem[] __asm__("s_08290120");
extern const char fmt_startFallback[] __asm__("s_08290168");
extern const char fmt_start[] __asm__("s_082901ac");
extern const char trans_download[] __asm__("s_082901f0");
extern const char msg_begin[] __asm__("s_08290214");
extern const char msg_smNoInfo[] __asm__("s_08290268");
extern const char msg_noServiceType[] __asm__("s_082902ac");
extern const char msg_smDelete[] __asm__("s_082902f0");
extern const char msg_smAdd[] __asm__("s_08290344");
extern const char str_storageSm[] __asm__("s_08290394");
extern const char msg_smContacts[] __asm__("s_082903a4");
extern const char key_downloadService[] __asm__("s_08290400");
extern const char msg_meNoInfo[] __asm__("s_08290414");
extern const char msg_meDelete[] __asm__("s_08290458");
extern const char msg_meAdd[] __asm__("s_082904ac");
extern const char str_storageMe[] __asm__("s_082904fc");
extern const char msg_meContacts[] __asm__("s_0829050c");
extern const char msg_csNoInfo[] __asm__("s_08290568");
extern const char msg_csStorageStr[] __asm__("s_082905b4");
extern const char msg_csDelete[] __asm__("s_08290604");
extern const char msg_csAdd[] __asm__("s_0829065c");
extern const char str_vendorMotorola[] __asm__("s_082906b4");
extern const char str_pbap[] __asm__("s_082906cc");
extern const char str_pbap21[] __asm__("s_082906d4");
extern const char msg_enNoInfo[] __asm__("s_082906dc");
extern const char msg_enDelete[] __asm__("s_08290730");
extern const char msg_enAdd[] __asm__("s_08290790");
extern const char msg_enStorageStr[] __asm__("s_082907f0");
extern const char msg_enContacts[] __asm__("s_08290848");
extern const char msg_enStorage[] __asm__("s_082908b0");
extern const char msg_dumpNoResults[] __asm__("s_082908f0");
extern const char msg_dumpNoMsg[] __asm__("s_0829093c");
extern const char str_colon[] __asm__("s_08290984");
extern const char str_errorColon[] __asm__("s_08290988");
extern const char str_notRun[] __asm__("s_082909a0");
extern const char str_resultPrefix[] __asm__("s_082909ac");
extern const char str_ok[] __asm__("s_082909bc");
extern const char str_errorComma[] __asm__("s_082909c8");
extern const char str_storagePrefix[] __asm__("s_082909e0");
extern const char str_overflow[] __asm__("s_082909f0");
extern const char msg_dumpStorage[] __asm__("s_08290a04");
extern const char fmt_results[] __asm__("s_08290a3c");
extern const char msg_commit[] __asm__("s_0828bdb8");
extern const char msg_rollback[] __asm__("s_08290a6c");
extern const char msg_respFailed[] __asm__("s_08290ac4");
extern const char msg_abortRespFailed[] __asm__("s_08290b1c");
extern const char msg_aborted[] __asm__("s_08290b74");
extern const char msg_discarded[] __asm__("s_08290bc0");
extern const char str_0[] __asm__("d_082893a4");
extern const char str_1[] __asm__("d_082893a8");
extern const char str_2[] __asm__("d_0828b80c");
extern const char str_open[] __asm__("d_08290980");
extern const char str_comma[] __asm__("d_082909b8");
extern const char str_colonSpace[] __asm__("d_082909ec");

static __inline__ int sDeviceData_DownloadSM(struct DD *const m, enum StorageInfo *const pStorageInfo, int *const pServiceType,
                                            int *const pResults)
{
    struct OA_Device device;
    int id;
    const char *service;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    int ret = 1;

    id = 0;
    if (m == 0)
        ret = 5;
    else if (pStorageInfo == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_smNoInfo);
    } else if (pServiceType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noServiceType);
    } else {
        *pStorageInfo = 2;
        *pServiceType = 0;
        StarRec_PAL_memset(&device, 0, sizeof(device));
        ret = sDeviceData_GetDeviceID(m, 0, 0, &id);
        if (ret == 1 && id != 0) {
            if (ObjectAccessCore_Device_Delete(m->db, id) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_smDelete);
            }
        }
        if (ret == 1) {
            sDeviceData_SetDeviceName(m, sizeof(device.name), device.name);
            if (ObjectAccessCore_Device_Add(m->db, m->devGroup, &device) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_smAdd);
            } else if ((ret = sDeviceData_DevicePropertyAdd(m, device.id, key_simId, m->simId, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_imsi, m->imsi, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_switched, str_0, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_storage, str_storageSm, 0)) == 1)
            ret = sDeviceData_DevicePropertyAdd(m, device.id, key_hashcode, str_0, 0);
        }
        if (ret == 1) {
            if (sDeviceData_CalculataContactsAvailable(m, 0, &m->contactsAvailable) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_smContacts);
            }
        }
        if (ret == 1) {
            service = 0;
            ret = sDeviceData_ProcessDownload(m, 0, device.id, pResults);
            sDeviceData_CalcStorageInfoAndServiceType(m, pResults, pStorageInfo, pServiceType);
            if (Protocol_toStr(*pServiceType, &service) == 0)
                sDeviceData_DevicePropertyAdd(m, device.id, key_downloadService, service, 0);
            ret = 1;
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}

static __inline__ int sDeviceData_DownloadME(struct DD *const m, enum StorageInfo *const pStorageInfo, int *const pServiceType,
                                            int *const pResults)
{
    struct OA_Device device;
    int id = 0;
    const char *service;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    int ret = 1;

    if (m == 0)
        ret = 5;
    else if (pStorageInfo == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_meNoInfo);
    } else if (pServiceType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noServiceType);
    } else {
        *pStorageInfo = 2;
        *pServiceType = 0;
        StarRec_PAL_memset(&device, 0, sizeof(device));
        ret = sDeviceData_GetDeviceID(m, 1, 0, &id);
        if (ret == 1 && id != 0) {
            if (ObjectAccessCore_Device_Delete(m->db, id) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_meDelete);
            }
        }
        if (ret == 1) {
            sDeviceData_SetDeviceName(m, sizeof(device.name), device.name);
            if (ObjectAccessCore_Device_Add(m->db, m->devGroup, &device) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_meAdd);
            } else if ((ret = sDeviceData_DevicePropertyAdd(m, device.id, key_btAddr, m->address, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_imei, m->imei, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_switched, str_0, 0)) == 1
                 && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_storage, str_storageMe, 0)) == 1)
            ret = sDeviceData_DevicePropertyAdd(m, device.id, key_hashcode, str_0, 0);
        }
        if (ret == 1) {
            if (sDeviceData_CalculataContactsAvailable(m, 1, &m->contactsAvailable) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_meContacts);
            }
        }
        if (ret == 1) {
            service = 0;
            ret = sDeviceData_ProcessDownload(m, 1, device.id, pResults);
            sDeviceData_CalcStorageInfoAndServiceType(m, pResults, pStorageInfo, pServiceType);
            if (Protocol_toStr(*pServiceType, &service) == 0)
                sDeviceData_DevicePropertyAdd(m, device.id, key_downloadService, service, 0);
            ret = 1;
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}

static __inline__ int sDeviceData_DownloadCallstack(struct DD *const m, const int storage, enum StorageInfo *const pStorageInfo,
                                                    int *const pServiceType, int *const pResults)
{
    struct OA_Device device;
    const char *storageStr = 0;
    int id;
    const char *service;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    int ret = 1;
    int type = 0;

    id = 0;
    if (m == 0)
        ret = 5;
    else if (pStorageInfo == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_csNoInfo);
    } else if (pServiceType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noServiceType);
    } else if (DdStorage_toStr(storage, &storageStr) == 1) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_csStorageStr);
    } else {
        *pStorageInfo = 2;
        *pServiceType = 0;
        StarRec_PAL_memset(&device, 0, sizeof(device));
        ret = sDeviceData_GetDeviceID(m, storage, 0, &id);
        if (ret == 1 && id != 0) {
            if (ObjectAccessCore_Device_Delete(m->db, id) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_csDelete);
            }
        }
        if (ret == 1) {
            sDeviceData_SetDeviceName(m, sizeof(device.name), device.name);
            if (ObjectAccessCore_Device_Add(m->db, m->devGroup, &device) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_csAdd);
            } else if ((ret = sDeviceData_DevicePropertyAdd(m, device.id, key_btAddr, m->address, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_imei, m->imei, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_switched, str_0, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_storage, storageStr, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_hashcode, str_0, 0)) == 1) {
                const char *order = StarRec_PAL_strcmp(m->vendor, str_vendorMotorola) == 0 ? str_1 : str_0;

                ret = sDeviceData_DevicePropertyAdd(m, device.id, key_callstackOrder, order, 0);
            }
        }
        if (ret == 1) {
            switch (storage) {
            case 2:
                type = 2;
                break;
            case 3:
                type = 4;
                break;
            case 4:
                type = 5;
                break;
            case 14:
                type = 3;
                break;
            default:
                ret = 5;
                break;
            }
        }
        if (ret == 1) {
            service = 0;
            ret = sDeviceData_ProcessDownload(m, type, device.id, pResults);
            sDeviceData_CalcStorageInfoAndServiceType(m, pResults, pStorageInfo, pServiceType);
            if (Protocol_toStr(*pServiceType, &service) == 0)
                sDeviceData_DevicePropertyAdd(m, device.id, key_downloadService, service, 0);
            if (StarRec_PAL_strcmp(service, str_pbap) == 0 || StarRec_PAL_strcmp(service, str_pbap21) == 0)
                ObjectAccessCore_DevProp_Set(m->db, device.id, key_callstackOrder, str_2);
            ret = 1;
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}

static __inline__ int sDeviceData_DownloadEnhancedStorages(struct DD *const m, const int storage,
                                                           enum StorageInfo *const pStorageInfo, int *const pServiceType,
                                                           int *const pResults)
{
    struct OA_Device device;
    int id;
    const char *storageStr;
    const char *service;
    void *names = 0;
    void *values = 0;
    void *ids = 0;
    int type;
    int ret = 1;

    id = 0;
    if (m == 0)
        ret = 5;
    else if (pStorageInfo == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_enNoInfo);
    } else if (pServiceType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noServiceType);
    } else {
        *pStorageInfo = 2;
        *pServiceType = 0;
        StarRec_PAL_memset(&device, 0, sizeof(device));
        ret = sDeviceData_GetDeviceID(m, storage, 0, &id);
        if (ret == 1 && id != 0) {
            if (ObjectAccessCore_Device_Delete(m->db, id) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_enDelete);
            }
        }
        if (ret == 1) {
            sDeviceData_SetDeviceName(m, sizeof(device.name), device.name);
            if (ObjectAccessCore_Device_Add(m->db, m->devGroup, &device) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_enAdd);
            } else if ((ret = sDeviceData_DevicePropertyAdd(m, device.id, key_btAddr, m->address, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_imei, m->imei, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_switched, str_0, 0)) == 1
                       && (ret = sDeviceData_DevicePropertyAdd(m, device.id, key_hashcode, str_0, 0)) == 1) {
                storageStr = 0;
                if (DdStorage_toStr(storage, &storageStr) == 1) {
                    ret = 5;
                    CDispatcher_SendError2Router(m->owner, msg_enStorageStr);
                } else
                    ret = sDeviceData_DevicePropertyAdd(m, device.id, key_storage, storageStr, 0);
            }
        }
        if (ret == 1) {
            if (sDeviceData_CalculataContactsAvailable(m, storage, &m->contactsAvailable) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_enContacts);
            }
        }
        if (ret == 1) {
            type = 0;
            service = 0;
            switch (storage) {
            case 9:
                type = 7;
                break;
            case 10:
                type = 8;
                break;
            case 11:
                type = 9;
                break;
            case 12:
                type = 10;
                break;
            case 13:
                type = 11;
                break;
            default:
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_enStorage);
                break;
            }
            if (ret == 1) {
                ret = sDeviceData_ProcessDownload(m, type, device.id, pResults);
                sDeviceData_CalcStorageInfoAndServiceType(m, pResults, pStorageInfo, pServiceType);
                if (Protocol_toStr(*pServiceType, &service) == 0)
                    sDeviceData_DevicePropertyAdd(m, device.id, key_downloadService, service, 0);
                ret = 1;
            }
        }
    }
    if (names != 0)
        GCFStrArray_DeInit(&names);
    if (values != 0)
        GCFStrArray_DeInit(&values);
    if (ids != 0)
        GCFStrArray_DeInit(&ids);
    return ret;
}

static __inline__ void sDeviceData_DumpDownloadResults(struct DD *const m, const int storage, const int *const pResults,
                                                       char *const pDumpMsg, unsigned int size)
{
    char body[512];
    char resultName[32];
    char serviceName[32];
    const char *storageStr = 0;
    const char *service;
    const char *resultStr;
    char *name;
    unsigned int len;
    unsigned int i;
    unsigned int k;

    if (m == 0)
        return;
    if (pResults == 0)
        CDispatcher_SendError2Router(m->owner, msg_dumpNoResults);
    else if (pDumpMsg == 0)
        CDispatcher_SendError2Router(m->owner, msg_dumpNoMsg);
    else if (DdStorage_toStr(storage, &storageStr) == 0) {
        memset(body, 0, sizeof(body));
        resultName[31] = 0;
        serviceName[31] = 0;
        for (i = 0; i < m->numServices; i++) {
            if (Protocol_toStr(m->services[i], &service) == 0) {
                len = StarRec_PAL_strlen(service);
                StarRec_PAL_strncpy(serviceName, service, len > 31 ? 31 : len + 1);
                name = serviceName;
                for (k = 0; k < StarRec_PAL_strlen(name); k++)
                    if (name[k] >= 'A' && name[k] <= 'Z')
                        name[k] += 'a' - 'A';
                StarRec_PAL_strcat(body, str_open);
                StarRec_PAL_strcat(body, name);
                StarRec_PAL_strcat(body, str_colon);
            } else
                StarRec_PAL_strcat(body, str_errorColon);
            if (pResults[i] == -1)
                StarRec_PAL_strcat(body, str_notRun);
            else if (DdResult_toStr(pResults[i], &resultStr) == 0) {
                len = StarRec_PAL_strlen(resultStr);
                StarRec_PAL_strncpy(resultName, resultStr, len > 31 ? 31 : len + 1);
                name = resultName;
                if (StarRec_PAL_strncmp(name, str_resultPrefix, StarRec_PAL_strlen(str_resultPrefix)) == 0)
                    name += StarRec_PAL_strlen(str_resultPrefix);
                if (pResults[i] != 1) {
                    for (k = 0; k < StarRec_PAL_strlen(name); k++)
                        if (name[k] >= 'A' && name[k] <= 'Z')
                            name[k] += 'a' - 'A';
                    StarRec_PAL_strcat(body, name);
                    StarRec_PAL_strcat(body, str_comma);
                } else
                    StarRec_PAL_strcat(body, str_ok);
            } else
                StarRec_PAL_strcat(body, str_errorComma);
        }
        if (StarRec_PAL_strncmp(storageStr, str_storagePrefix, StarRec_PAL_strlen(str_storagePrefix)) == 0)
            storageStr += StarRec_PAL_strlen(str_storagePrefix);
        StarRec_PAL_strcpy(pDumpMsg, storageStr);
        StarRec_PAL_strcat(pDumpMsg, str_colonSpace);
        if (StarRec_PAL_strlen(pDumpMsg) + StarRec_PAL_strlen(body) < size)
            StarRec_PAL_strcat(pDumpMsg, body);
        else
            StarRec_PAL_strcat(pDumpMsg, str_overflow);
    } else
        CDispatcher_SendError2Router(m->owner, msg_dumpStorage);
}

static __inline__ int sDeviceData_Download(struct DD *const m, const int count, const int *const pStorageTypeList,
                                           enum StorageInfo **const ppStorageInfo, int **const ppServiceType)
{
    int ret;
    int stop;
    const char *storageStr;
    int i;
    int *pDownloadResults;
    int k;

    ret = 1;
    k = 0;
    storageStr = 0;
    stop = 0;
    pDownloadResults = 0;

    if (pStorageTypeList == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_noTypeList);
    } else if (m->simState != 2) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_simNotReady);
    } else if (DeviceData_GetControlMode(m) != 2) {
        ret = 3;
        CDispatcher_SendError2Router(m->owner, msg_notOpen);
    } else if (GCFStrArray_RemoveAll(m->serviceList) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, msg_removeAll);
    } else {
        if (StarRec_PAL_strlen(m->address) != 0 && StarRec_PAL_strcmp(m->address, str_noAddress) != 0
            && DD_BssGapServiceListGet_Call(m, m->address, m->serviceList) == 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_serviceList);
        }
        if (ret == 1) {
            m->contactsRead = 0;
            if ((*ppStorageInfo = internStarRec_PAL_calloc(count, sizeof(**ppStorageInfo))) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_calloc1);
            } else
                for (i = 0; i < count; i++)
                    (*ppStorageInfo)[i] = 2;
            if ((*ppServiceType = internStarRec_PAL_calloc(count, sizeof(**ppServiceType))) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_calloc2);
            } else
                for (i = 0; i < count; i++)
                    (*ppServiceType)[i] = 0;
            if ((pDownloadResults = internStarRec_PAL_calloc(m->numServices, sizeof(*pDownloadResults))) == 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_calloc3);
            } else
                for (i = 0; i < count && ret == 1; i++) {
                    for (k = 0; k < m->numServices; k++)
                        pDownloadResults[k] = -1;
                    if (DeviceData_GetControlMode(m) != 2) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_loopNotOpen);
                    } else if (DeviceData_GetBreakDownload(m) == 1) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_break);
                    } else if (SharedMemAccess_Set(m->shm, &stop) != 0) {
                        ret = 5;
                        CDispatcher_SendError2Router(m->owner, msg_sharedMem);
                    } else {
                        if (DdStorage_toStr(pStorageTypeList[i], &storageStr) == 0) {
                            char buf[128];

                            *buf = str_empty[0];
                            memset(buf + 1, 0, sizeof(buf) - 1);
                            if (m->fallback)
                                StarRec_PAL_sprintf(buf, fmt_startFallback, storageStr);
                            else
                                StarRec_PAL_sprintf(buf, fmt_start, storageStr);
                            CDispatcher_SendInfo2Router(m->owner, buf);
                        }
                        if (ObjectAccessCore_Begin(m->db, trans_download) != 1) {
                            const char *error = 0;

                            ret = 5;
                            CDispatcher_SendError2Router(m->owner, msg_begin);
                            ObjectAccessCore_GetError(m->db, &error);
                            CDispatcher_SendError2Router(m->owner, error);
                        } else {
                            m->contactsSkipped = 0;
                            m->limited = 0;
                            switch (pStorageTypeList[i]) {
                            case 0:
                                m->limited = 1;
                                ret = sDeviceData_DownloadSM(m, &(*ppStorageInfo)[i], &(*ppServiceType)[i], pDownloadResults);
                                break;
                            case 1:
                                m->limited = 1;
                                ret = sDeviceData_DownloadME(m, &(*ppStorageInfo)[i], &(*ppServiceType)[i], pDownloadResults);
                                break;
                            case 2:
                            case 3:
                            case 4:
                            case 14:
                                ret = sDeviceData_DownloadCallstack(m, pStorageTypeList[i], &(*ppStorageInfo)[i],
                                                                    &(*ppServiceType)[i], pDownloadResults);
                                break;
                            case 5:
                            case 6:
                            case 7:
                            case 8:
                                (*ppStorageInfo)[i] = 0;
                                (*ppServiceType)[i] = 0;
                                ret = 1;
                                break;
                            case 9:
                            case 10:
                            case 11:
                            case 12:
                            case 13:
                                m->limited = 1;
                                ret = sDeviceData_DownloadEnhancedStorages(m, pStorageTypeList[i], &(*ppStorageInfo)[i],
                                                                           &(*ppServiceType)[i], pDownloadResults);
                                break;
                            default:
                                ret = 3;
                                break;
                            }
                            {
                                char dump[512];
                                char msg[700];
                                char *d = dump;

                                *d = str_empty[0];
                                memset(d + 1, 0, sizeof(dump) - 1);
                                memset(msg, 0, sizeof(msg));
                                sDeviceData_DumpDownloadResults(m, pStorageTypeList[i], pDownloadResults, dump, sizeof(dump));
                                StarRec_PAL_sprintf(msg, fmt_results, dump);
                                CDispatcher_SendInfo2Router(m->owner, msg);
                            }
                            switch ((*ppStorageInfo)[i]) {
                            case 0:
                            case 1:
                            case 4:
                                if (ObjectAccessCore_Commit(m->db, trans_download) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(m->owner, msg_commit);
                                }
                                break;
                            default:
                                if (ObjectAccessCore_Rollback(m->db, trans_download) != 1) {
                                    ret = 5;
                                    CDispatcher_SendError2Router(m->owner, msg_rollback);
                                }
                                break;
                            }
                        }
                    }
                }
        }
    }
    if (pDownloadResults != 0)
        internStarRec_PAL_free(pDownloadResults);
    return ret;
}

void DD_GcfMsgMgr_Call_DownloadCB(void *arg, int status) __asm__("FUN_08082858");

void DD_GcfMsgMgr_Call_DownloadCB(void *arg, int status)
{
    struct DD_downloadCall *ctx = arg;
    enum StorageInfo *pStorageInfo = 0;
    int *pServiceType = 0;
    int ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = sDeviceData_Download(ctx->m, ctx->count, ctx->storages, &pStorageInfo, &pServiceType);
            if (DeviceData_Download_SysCallResp(ctx->m, ctx->resp, ret, pStorageInfo, pServiceType, ctx->count) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->resp = 0;
        } else if (status == 2) {
            if (DeviceData_Common_SysCallResp(ctx->m, ctx->resp, id_result, str_aborted) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_abortRespFailed);
            else
                ctx->resp = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (pStorageInfo != 0)
        internStarRec_PAL_free(pStorageInfo);
    if (pServiceType != 0)
        internStarRec_PAL_free(pServiceType);
    if (ctx->resp != 0)
        GCFStruct_FreeGCFStruct(ctx->resp);
    if (ctx->storages != 0)
        internStarRec_PAL_free(ctx->storages);
    internStarRec_PAL_free(ctx);
}
