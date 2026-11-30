/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    void *arg;
};

struct GPhonePb {
    unsigned int open : 1;
    unsigned int failed : 1;
    unsigned int busy : 1;
    unsigned int : 2;
    unsigned int read : 1;
    unsigned int : 1;
    unsigned int listed : 1;
    unsigned int : 24;
    char pad04[0x0c - 0x04];
    void *ctx;
    void *srv;
    char job[0x34 - 0x14];
    int timeout;
    int retry;
    unsigned int arg;
    unsigned int f40;
    char pad44[0x48 - 0x44];
    char cmd[0x108 - 0x48];
    int storage;
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

int GPhoneSrv_GetSignal(void *s) __asm__("FUN_0815b3de");
int GPhoneSrv_GetState(void *s) __asm__("FUN_0815b32c");
int GPhoneSrv_SetParam17(void *s, unsigned int v) __asm__("FUN_0815aee0");
unsigned char GPhoneJob_Resend(void *j, unsigned int delay) __asm__("FUN_08167318");
int GPhonePb_CpbsSet(struct GPhonePb *p, void *cb, unsigned int storage) __asm__("FUN_081a41ac");
unsigned char GPhonePb_CpbsRead(struct GPhonePb *p, void *cb) __asm__("FUN_081a4264");
void GPhonePb_PostInitDone(void *pv, unsigned int status) __asm__("FUN_081a4da4");

void GPhonePb_PostInitDone(void *pv, unsigned int status)
{
    struct GPhonePb *p = pv;
    int ret;
    int s = GPhoneSrv_GetSignal(p->srv);
    p->failed = status != 0;
    if (status == 0) {
        if (p->storage != 0 && p->read && s != 5) {
            if (p->listed)
                GPhoneSrv_SetParam17(p->srv, 3);
            else if (GPhonePb_CpbsSet(p, GPhonePb_PostInitDone, 0) == 0)
                p->listed = !p->listed;
        } else if ((s != 3 && s != 5) || !p->read)
            ret = GPhonePb_CpbsRead(p, GPhonePb_PostInitDone);
    } else if (GPhoneSrv_GetState(p->srv) == 2 && s != 3 && s != 5) {
        if (p->f40 > 1)
            GPhoneSrv_SetParam17(p->srv, 3);
        else {
            p->f40++;
            ret = GPhoneJob_Resend(p->job, p->arg);
        }
    }
}
