/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid_param[] __asm__("s_08248474");
extern const char msg_invalid_type[] __asm__("s_082484b4");

struct VCard {
    void *owner;
};

int sVCard_VCard_SysCallCB(struct VCard *self, int *pCallGCFStruct) __asm__("FUN_0805046c");

int sVCard_VCard_SysCallCB(struct VCard *self, int *pCallGCFStruct)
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
