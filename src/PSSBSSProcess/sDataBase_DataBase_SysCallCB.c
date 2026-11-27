/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_invalid_param[] __asm__("s_082c4c78");
extern const char msg_invalid_type[] __asm__("s_082c4cbc");

struct DataBase {
    int pad0[2];
    void *owner;
};

int sDataBase_DataBase_SysCallCB(struct DataBase *self, int *pCallGCFStruct) __asm__("FUN_080a5a58");

int sDataBase_DataBase_SysCallCB(struct DataBase *self, int *pCallGCFStruct)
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
