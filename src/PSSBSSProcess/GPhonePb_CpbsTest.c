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
    unsigned int : 4;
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

extern const char s_ATCPBS_T[] __asm__("s_0835a87c");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct GPhonePb *p) __asm__("FUN_081672e4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");

int GPhonePb_CpbsTest(struct GPhonePb *p, void *cb) __asm__("FUN_081a4010");

int GPhonePb_CpbsTest(struct GPhonePb *p, void *cb)
{
    int ret = 0;
    if (GPhoneJob_GetState(p->job) == 0) {
        sprintf(p->cmd, s_ATCPBS_T);
        if (GPhoneJob_Start(p->job, p->cmd, p->timeout, 0, p->retry, cb, p) != 0)
            ret = -2;
    } else
        ret = GPhoneJob_Trigger(p->job);
    return ret;
}
