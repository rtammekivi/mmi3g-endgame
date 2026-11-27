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

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhonePb_CpbsTest(struct GPhonePb *p, void *cb) __asm__("FUN_081a4010");
void GPhonePb_PostInitDone(void) __asm__("FUN_081a4da4");

int GPhonePb_PostInit(struct GPhonePb *p) __asm__("FUN_081a414c");

int GPhonePb_PostInit(struct GPhonePb *p)
{
    int ret = 0;
    int s;
    p->f40 = 0;
    p->listed = 0;
    s = GPhoneSrv_GetSignal(p->srv);
    if (s != 3 && s != 5) {
        p->storage = 12;
        ret = GPhonePb_CpbsTest(p, GPhonePb_PostInitDone);
    }
    return ret;
}
