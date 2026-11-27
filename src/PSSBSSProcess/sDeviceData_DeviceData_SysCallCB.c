/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid_param[] __asm__("s_0829c280");
extern const char msg_invalid_type[] __asm__("s_0829c2c8");

struct DeviceData {
    void *owner;
};

int sDeviceData_DeviceData_SysCallCB(struct DeviceData *self, int *pCallGCFStruct) __asm__("FUN_0808a8d4");

int sDeviceData_DeviceData_SysCallCB(struct DeviceData *self, int *pCallGCFStruct)
{
    int ret = 0;

    if (self == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_param);
    } else if (*pCallGCFStruct != 1) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
    }
    return ret;
}
