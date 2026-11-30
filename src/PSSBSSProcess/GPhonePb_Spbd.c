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
    int raw;
    char cmd[0x108 - 0x48];
    int storage;
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

extern const char s_ATSPBD_S[] __asm__("s_0835a8ec");

char *GPhonePb_StorageName(unsigned int storage) __asm__("FUN_081a3cdc");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhonePb_Spbd(struct GPhonePb *p, void *cb, const char *cmd, unsigned int storage) __asm__("FUN_081a4b64");

int GPhonePb_Spbd(struct GPhonePb *p, void *cb, const char *cmd, unsigned int storage)
{
    int ret = 0;
    char *name;

    if (GPhoneJob_GetState(p->job) == 0) {
        if (cmd != 0) {
            p->raw = 1;
            StarRec_PAL_strncpy(p->cmd, cmd, sizeof(p->cmd) - 1);
        } else {
            name = GPhonePb_StorageName(storage);
            sprintf(p->cmd, s_ATSPBD_S, name);
            p->storage = 12;
            p->f5 = 0;
            p->listed = 0;
            p->f3 = 0;
            p->f4 = 0;
        }
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, cb, p) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}
