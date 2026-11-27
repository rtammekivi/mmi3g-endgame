/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg);

extern const char msg_no_instance[] __asm__("s_082e5bec");
extern const char msg_invalid_service[] __asm__("s_082e5c40");
extern const char msg_invalid_object[] __asm__("s_082e5c78");

struct DA_SmlHandle {
    void *owner;
    char pad04[0xb8];
    int state;
    char pad0c0[0x1c];
    int service;
    char pad0e0[0x7c];
    void *pSyncMlObject;
};

int DataAccess_SmlCheckUserHandle(struct DA_SmlHandle *self) __asm__("FUN_080d7388");

int DataAccess_SmlCheckUserHandle(struct DA_SmlHandle *self)
{
    int ret = 1;

    if (self != 0 && self->owner != 0) {
        if (self->state != 1)
            CDispatcher_SendError2Router(self->owner, msg_no_instance);
        else if (self->service != 5)
            CDispatcher_SendError2Router(self->owner, msg_invalid_service);
        else if (self->pSyncMlObject == 0)
            CDispatcher_SendError2Router(self->owner, msg_invalid_object);
        else
            ret = 0;
    }
    return ret;
}
