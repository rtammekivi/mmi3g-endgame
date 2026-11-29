/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Protocol_open(void *protocol, const char *addr, int prot, void (*cb)(void), void *user) __asm__("FUN_080ae574");
void sDataAccess_ProtocolCB(void) __asm__("FUN_08062fa0");

extern const char str_addr[] __asm__("s_08265d18");
extern const char msg_irmc[] __asm__("s_08265d2c");
extern const char msg_fbus[] __asm__("s_08265d88");
extern const char msg_fbusl2c[] __asm__("s_08265ddc");
extern const char msg_noService[] __asm__("s_08265e34");

struct DataAccess {
    void *owner;
    int pad;
    void *protocol;
};

int sDataAccess_ProtocolOpen(struct DataAccess *self, int service) __asm__("FUN_08062a94");

int sDataAccess_ProtocolOpen(struct DataAccess *self, int service)
{
    int ret = 0;

    if (self != 0 && self->owner != 0) {
        if (service == 0) {
            if (Protocol_open(self->protocol, str_addr, 0, sDataAccess_ProtocolCB, self) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_irmc);
            }
        } else if (service == 1) {
            if (Protocol_open(self->protocol, str_addr, 1, sDataAccess_ProtocolCB, self) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_fbus);
            }
        } else if (service == 2) {
            if (Protocol_open(self->protocol, str_addr, 2, sDataAccess_ProtocolCB, self) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(self->owner, msg_fbusl2c);
            }
        } else {
            ret = 1;
            CDispatcher_SendError2Router(self->owner, msg_noService);
        }
    }
    return ret;
}
