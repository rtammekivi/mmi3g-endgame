/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneNadCmd {
    int id;
    int type;
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    char pad0c[0x48 - 0x0c];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe4 - 0x10];
    int open;
    char pade8[0xc88 - 0xe8];
    int phoneType;
    char padc8c[0xff8 - 0xc8c];
    unsigned int modemState;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GPhone_Execute(void *phone, struct sPhoneNadCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ProcessNADModemState(void *handle, unsigned int state) __asm__("FUN_0812b254");

extern const char msg_type[] __asm__("s_08323cd4");
extern const char msg_execute[] __asm__("s_08323d08");

int sPhone_ProcessNADModemState(void *handle, unsigned int state)
{
    int err = 0;
    struct sPhoneNadCmd cmd;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (p->open == 1) {
            if (p->phoneType != 1) {
                CDispatcher_SendError2Router(p->owner, msg_type);
                err = 1;
            } else {
                cmd.type = 101;
                cmd.flags = 1;
                cmd.id = 0;
                if (state & 4)
                    cmd.b0 = 1;
                else
                    cmd.b0 = 0;
                if (state & 8)
                    cmd.b1 = 1;
                else
                    cmd.b1 = 0;
                if (state & 64)
                    cmd.b2 = 1;
                else
                    cmd.b2 = 0;
                if (state & 128)
                    cmd.b3 = 1;
                else
                    cmd.b3 = 0;
                if (GPhone_Execute(p->phone, &cmd, 0) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_execute);
                    err = 1;
                }
            }
        }
        p->modemState = state;
    }
    return err;
}
