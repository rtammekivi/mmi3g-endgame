/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid_param[] __asm__("s_0825b1f8");
extern const char msg_invalid_type[] __asm__("s_0825b238");
extern const char msg_invalid_ctrl[] __asm__("s_0825b26c");

struct Phonebook {
    void *owner;
};

int sPhonebook_Reset_CtrlCB(struct Phonebook *self, int *pCallGCFStruct) __asm__("FUN_0805d534");

int sPhonebook_Reset_CtrlCB(struct Phonebook *self, int *pCallGCFStruct)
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
