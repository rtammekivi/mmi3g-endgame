/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int : 1;
    unsigned int busy : 1;
    unsigned int f3 : 1;
    unsigned int f4 : 1;
    unsigned int f5 : 1;
    unsigned int f6 : 1;
    unsigned int listed : 1;
    unsigned int : 24;
    char pad04[0x0c - 0x04];
    void *ctx;
    void *srv;
    char job[0x34 - 0x14];
    int timeout;
    int retry;
    void *arg;
    int f40;
    char pad44[0x48 - 0x44];
    char cmd[0x108 - 0x48];
    int storage;
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

extern const char s_ATCPBS_S[] __asm__("s_0835a888");

char *GPhonePb_StorageName(unsigned int storage) __asm__("FUN_081a3cdc");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");

int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage)
{
    int ret = 0;
    char *name = GPhonePb_StorageName(storage);
    if (*name == 0)
        ret = -1;
    else if (GPhoneJob_GetState(p->job) == 0) {
        sprintf(p->cmd, s_ATCPBS_S, name);
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, cb, p) != 0)
            ret = -2;
        else {
            p->storage = 12;
            p->f3 = 0;
            p->f4 = 0;
            p->f5 = 0;
        }
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}
