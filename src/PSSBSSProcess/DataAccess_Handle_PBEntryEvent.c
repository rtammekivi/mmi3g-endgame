/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccessPB {
    char pad00[0x2c];
    int handle;
    char pad30[0x34 - 0x30];
    unsigned int current;
    int started;
};

struct DataAccess {
    void *owner;
    char pad04[0x38 - 0x04];
    void *eventDest;
    char pad3c[0x60 - 0x3c];
    int mode;
    char pad64[0xbc - 0x64];
    struct DataAccessPB pb;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DataAccess_DeviceData_PBEntryEvent(struct DataAccess *da, int a, int b, int c, int d, unsigned int e, int f)
    __asm__("FUN_080697ec");
int DataAccess_Phonebook_PBEntryEvent(struct DataAccess *da, int a, int b, int c, int d) __asm__("FUN_08062c1c");

extern const char msg_noDest[] __asm__("s_0826df98");
extern const char msg_deviceFailed[] __asm__("s_0826dfd8");
extern const char msg_handleDeviceFailed[] __asm__("s_0826e030");
extern const char msg_phonebookFailed[] __asm__("s_0826e08c");

int DataAccess_Handle_PBEntryEvent(struct DataAccess *da, int type, int entry, unsigned int index, int arg)
    __asm__("FUN_08069a7c");

int DataAccess_Handle_PBEntryEvent(struct DataAccess *da, int type, int entry, unsigned int index, int arg)
{
    int ret = 0;

    if (da == 0 || da->owner == 0)
        ret = 1;
    else if (da->eventDest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(da->owner, msg_noDest);
    } else if (da->mode == 1) {
        if (type != 2 && entry != 0) {
            if (index != da->pb.current) {
                if (da->pb.started == 1 && index > da->mode) {
                    if (DataAccess_DeviceData_PBEntryEvent(da, -1, 0, 1, da->mode, index, entry) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(da->owner, msg_deviceFailed);
                    }
                    da->pb.started = 0;
                }
                if (da->pb.started == 0) {
                    if (DataAccess_DeviceData_PBEntryEvent(da, -1, 0, 0, 1, index, entry) != 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(da->owner, msg_deviceFailed);
                    }
                    da->pb.started = 1;
                }
                if (DataAccess_DeviceData_PBEntryEvent(da, 3, 1, 3, 1, index, entry) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_handleDeviceFailed);
                }
                if (DataAccess_DeviceData_PBEntryEvent(da, 5, 1, 5, 1, index, entry) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_handleDeviceFailed);
                }
                da->pb.current = index;
            } else if (DataAccess_DeviceData_PBEntryEvent(da, 5, 1, 5, da->mode, index, entry) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_handleDeviceFailed);
            }
        } else {
            if (da->pb.started == 1 && index != 0) {
                if (DataAccess_DeviceData_PBEntryEvent(da, -1, 0, 1, da->mode, index, entry) != 0) {
                    ret = 1;
                    CDispatcher_SendError2Router(da->owner, msg_deviceFailed);
                }
                da->pb.started = 0;
            }
            if (DataAccess_DeviceData_PBEntryEvent(da, -1, 2, 38, 1, da->pb.handle, entry) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(da->owner, msg_handleDeviceFailed);
            }
            da->pb.started = 0;
            da->pb.current = 0;
        }
    } else {
        ret = DataAccess_Phonebook_PBEntryEvent(da, type, entry, da->pb.handle, arg);
        if (ret != 0)
            CDispatcher_SendError2Router(da->owner, msg_phonebookFailed);
    }
    return ret;
}
