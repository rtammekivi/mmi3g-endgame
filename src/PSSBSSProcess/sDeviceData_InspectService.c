/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x598 - 0x04];
    void *services;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStrArray_GetNumOfItems(void *arr, int *n) __asm__("FUN_08047580");
int GCFStrArray_Contained(void *arr, const char *str) __asm__("FUN_08046fec");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char msg_badService[] __asm__("s_0828d46c");
extern const char msg_numFailed[] __asm__("s_0828d4a8");
extern const char msg_empty[] __asm__("s_0828d4f8");
extern const char fmt_notSupported[] __asm__("s_0828d52c");
extern const char fmt_supported[] __asm__("s_0828d568");
extern const char msg_containedFailed[] __asm__("s_0828d5a0");

int sDeviceData_InspectService(struct DD *m, const char *service) __asm__("FUN_0807fb58");

int sDeviceData_InspectService(struct DD *m, const char *service)
{
    int ret = 0;
    char buf[128];
    int n = 0;

    if (m != 0) {
        if (service == 0)
            CDispatcher_SendError2Router(m->owner, msg_badService);
        else if (GCFStrArray_GetNumOfItems(m->services, &n) != 0)
            CDispatcher_SendError2Router(m->owner, msg_numFailed);
        else if (n == 0) {
            ret = 3;
            CDispatcher_SendError2Router(m->owner, msg_empty);
        } else
            switch (GCFStrArray_Contained(m->services, service)) {
            case 5:
                ret = 2;
                StarRec_PAL_sprintf(buf, fmt_notSupported, service);
                CDispatcher_SendInfo2Router(m->owner, buf);
                break;
            case 6:
                ret = 1;
                StarRec_PAL_sprintf(buf, fmt_supported, service);
                CDispatcher_SendInfo2Router(m->owner, buf);
                break;
            default:
                CDispatcher_SendError2Router(m->owner, msg_containedFailed);
            }
    }
    return ret;
}
