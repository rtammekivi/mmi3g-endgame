/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceData {
    void *owner;
};

struct DDMsgQueueData {
    int type;
    char pad04[0x48 - 0x04];
    void *a;
    void *b;
};

extern const char msg_invalid[] __asm__("s_08288648");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");

int sDeviceData_DeleteMsgQueueData(struct DeviceData *dd, struct DDMsgQueueData **pp) __asm__("FUN_0807b8e4");

int sDeviceData_DeleteMsgQueueData(struct DeviceData *dd, struct DDMsgQueueData **pp)
{
    int ret = 1;

    if (dd == 0)
        ret = 5;
    else if (pp == 0) {
        ret = 5;
        CDispatcher_SendError2Router(dd->owner, msg_invalid);
    } else if (*pp != 0) {
        if ((*pp)->type == 3) {
            if ((*pp)->a != 0)
                GCFStrArray_DeInit(&(*pp)->a);
            if ((*pp)->b != 0)
                GCFStrArray_DeInit(&(*pp)->b);
        }
        StarRec_PAL_free(*pp);
        *pp = 0;
    }
    return ret;
}
