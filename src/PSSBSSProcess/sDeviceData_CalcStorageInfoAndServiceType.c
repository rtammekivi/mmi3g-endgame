/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
enum StorageInfo { STORAGE_INFO_0 };
struct DeviceData {
    void *owner;
    char pad04[0xe8 - 0x04];
    int numResults;
    char pad0ec[0x688 - 0xec];
    int *serviceTypes;
    char pad68c[0x6ec - 0x68c];
    int background;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");

extern const char s_noResults[] __asm__("s_0828dca4");
extern const char s_noStorageInfo[] __asm__("s_0828dcf8");
extern const char s_noServiceType[] __asm__("s_0828dd50");
extern const char s_emptyResults[] __asm__("s_0828dda8");
extern const char s_stoppedAfter[] __asm__("s_0828ddf8");
extern const char s_stopped[] __asm__("s_0828de84");
extern const char s_unknownResult[] __asm__("s_0828deec");

int sDeviceData_CalcStorageInfoAndServiceType(struct DeviceData *m, int *results, enum StorageInfo *storageInfo,
                                              int *serviceType) __asm__("FUN_08080310");

static __inline__ int sDeviceData_HasResult(const int *results, int num, int value)
{
    int full = 0;
    int n;

    if (results != 0)
        for (n = 0; n < num; n++)
            if (results[n] == value)
                full = 1;
    return full;
}

int sDeviceData_CalcStorageInfoAndServiceType(struct DeviceData *m, int *results, enum StorageInfo *storageInfo,
                                              int *serviceType)
{
    unsigned int last = 1;
    int ret = 1;
    int i = 0;
    int found;
    int n;
    int full;

    if (m == 0)
        goto out;
    if (results == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_noResults);
        goto out;
    }
    if (storageInfo == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_noStorageInfo);
        goto out;
    }
    if (serviceType == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_noServiceType);
        goto out;
    }
    *serviceType = 0;
    *storageInfo = 2;
    found = 0;
    for (i = m->numResults - 1; (i >= 0) & (found == 0); i--)
        if (results[i] != -1) {
            last = results[i];
            found = 1;
        }
    if (found == 0) {
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_emptyResults);
        goto out;
    }
    i++;
    switch (last) {
    case 1:
        *storageInfo = 0;
        *serviceType = m->serviceTypes[i];
        break;
    case 4:
    case 5:
    case 6:
        *storageInfo = 2;
        *serviceType = m->serviceTypes[i];
        break;
    case 7:
        *storageInfo = 1;
        *serviceType = m->serviceTypes[i];
        break;
    case 9:
        *storageInfo = 3;
        *serviceType = m->serviceTypes[i];
        break;
    case 10:
        *storageInfo = 4;
        *serviceType = m->serviceTypes[i];
        break;
    case 11:
        if (m->background != 0) {
            if (i == m->numResults - 1) {
                *storageInfo = 6;
                *serviceType = 0;
            } else {
                CDispatcher_SendInfo2Router(m->owner, s_stoppedAfter);
                *storageInfo = 2;
                *serviceType = 0;
            }
        } else {
            *storageInfo = 2;
            *serviceType = m->serviceTypes[i];
        }
        break;
    case 0:
    case 2:
    case 3:
        if (m->background != 0) {
            if (i == m->numResults - 1) {
                full = sDeviceData_HasResult(results, m->numResults, 11);
                if (full) {
                    *storageInfo = 6;
                    *serviceType = 0;
                } else {
                    *serviceType = 0;
                    *storageInfo = 5;
                }
            } else {
                CDispatcher_SendInfo2Router(m->owner, s_stopped);
                *storageInfo = 2;
                *serviceType = 0;
            }
        } else if (i != m->numResults - 1) {
            CDispatcher_SendInfo2Router(m->owner, s_stopped);
            *storageInfo = 2;
            *serviceType = 0;
        } else {
            *storageInfo = 2;
            *serviceType = 0;
        }
        break;
    case 8:
    default:
        ret = 5;
        CDispatcher_SendError2Router(m->owner, s_unknownResult);
        if (m->background != 0) {
            *storageInfo = 6;
            *serviceType = 0;
        } else {
            *storageInfo = 2;
            *serviceType = 0;
        }
        break;
    }
out:
    return ret;
}
