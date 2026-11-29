/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
};

extern const char msg_invalid_param[] __asm__("s_082a2614");
extern const char msg_invalid_type[] __asm__("s_082a265c");
extern const char msg_resp[] __asm__("s_082a2698");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");

int sDeviceData_DownloadEx_SysCallCB(struct DeviceData *self, int *pCallGCFStruct) __asm__("FUN_0808df48");

int sDeviceData_DownloadEx_SysCallCB(struct DeviceData *self, int *pCallGCFStruct)
{
    int ret = 0;
    void *resp = 0;

    if (self == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_param);
    } else if (pCallGCFStruct[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
    } else if (GCFStruct_CreateRespHeader(pCallGCFStruct, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_resp);
    }
    return ret;
}
