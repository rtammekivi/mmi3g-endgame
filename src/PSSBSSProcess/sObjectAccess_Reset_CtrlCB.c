/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid_param[] __asm__("s_08270430");
extern const char msg_invalid_type[] __asm__("s_08270474");
extern const char msg_invalid_ctrl[] __asm__("s_082704a8");

struct ObjectAccess {
    void *owner;
};

int sObjectAccess_Reset_CtrlCB(struct ObjectAccess *self, int *pCallGCFStruct) __asm__("FUN_0806b0e8");

int sObjectAccess_Reset_CtrlCB(struct ObjectAccess *self, int *pCallGCFStruct)
{
    int ret = 0;

    if (self == 0)
        ret = 1;
    else if (pCallGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_param);
    } else if (pCallGCFStruct[0] != 5) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_type);
    } else if (pCallGCFStruct[1] != 12) {
        ret = 1;
        CDispatcher_SendError2Router(self->owner, msg_invalid_ctrl);
    }
    return ret;
}
