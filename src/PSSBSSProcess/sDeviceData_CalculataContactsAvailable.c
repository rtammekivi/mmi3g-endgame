/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x28 - 0x04];
    void *core;
    void *callCore;
    char pad30[0x644 - 0x30];
    int maxContacts;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DD_IsCallState(int state) __asm__("FUN_0807c3c0");
int ObjectAccessCore_ObjType_GetObjectCount(void *core, int type, int *count) __asm__("FUN_080769dc");
int ObjectAccessCore_Object_GetCount(void *core, int device, int type, int *count) __asm__("FUN_080757e4");
int sDeviceData_ObjectSummation(struct DD *m, int state, int type, int *device) __asm__("FUN_0807c3dc");

extern const char msg_summationFailed[] __asm__("s_0828d008");
extern const char msg_getCountFailed[] __asm__("s_0828d06c");

int sDeviceData_CalculataContactsAvailable(struct DD *m, int state, int *pAvailable) __asm__("FUN_0807f818");

int sDeviceData_CalculataContactsAvailable(struct DD *m, int state, int *pAvailable)
{
    int ret = 1;
    int total = 0;
    int count = 0;
    int avail = 0;
    int device = 0;

    if (m == 0)
        ret = 4;
    else if (pAvailable == 0)
        ret = 4;
    else {
        if (ObjectAccessCore_ObjType_GetObjectCount(DD_IsCallState(state) == 1 ? m->callCore : m->core, 1, &total) != 1
            || sDeviceData_ObjectSummation(m, state, 1, &device) != 1) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_summationFailed);
        } else if (device != 0) {
            if (ObjectAccessCore_Object_GetCount(DD_IsCallState(state) == 1 ? m->callCore : m->core, device, 1,
                                                 &count) != 1) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_getCountFailed);
            } else
                avail = m->maxContacts - total + count;
        } else
            avail = m->maxContacts - total;
        if (avail > 0)
            *pAvailable = avail;
        else
            *pAvailable = 0;
    }
    return ret;
}
