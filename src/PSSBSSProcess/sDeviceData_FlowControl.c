/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x20 - 0x04];
    void *shm;
    char pad24[0x5a8 - 0x24];
    unsigned int highMark;
    unsigned int lowMark;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int DeviceData_GetFlowControl(struct DD *m) __asm__("FUN_0807e090");
int DD_DAFlowControl_Call(struct DD *m, int on) __asm__("FUN_08089258");
int SharedMemAccess_Set(void *shm, int *value) __asm__("FUN_0805c884");

extern const char msg_callFailed[] __asm__("s_0828c8f4");
extern const char msg_setFailed[] __asm__("s_0828c940");

int sDeviceData_FlowControl(struct DD *m, unsigned int level) __asm__("FUN_0807f160");

int sDeviceData_FlowControl(struct DD *m, unsigned int level)
{
    int ret = 1;
    int stopped = 0;

    if (m == 0)
        ret = 4;
    else if (DeviceData_GetFlowControl(m) == 1) {
        if (level <= m->highMark) {
            stopped = 0;
            if (DD_DAFlowControl_Call(m, 1) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_callFailed);
            } else if (SharedMemAccess_Set(m->shm, &stopped) != 0) {
                ret = 5;
                CDispatcher_SendError2Router(m->owner, msg_setFailed);
            }
        }
    } else if (level >= m->lowMark) {
        stopped = 1;
        if (DD_DAFlowControl_Call(m, 0) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_callFailed);
        } else if (SharedMemAccess_Set(m->shm, &stopped) != 0) {
            ret = 5;
            CDispatcher_SendError2Router(m->owner, msg_setFailed);
        }
    }
    return ret;
}
