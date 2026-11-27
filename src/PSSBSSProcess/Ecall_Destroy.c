/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Ecall {
    unsigned int open : 1;
    unsigned int wait : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0x14 - 0x8];
    struct GPhoneReq req;
    char pad20[0x9c - 0x20];
    struct GPhoneReq req2;
    char pada8[0x124 - 0xa8];
    struct GPhoneReq req3;
    char pad130[0x1b8 - 0x130];
    unsigned char flags[0x1cc - 0x1b8];
    char task[0x378 - 0x1cc];
    char job[0x39c - 0x378];
    char job2[0x5e4 - 0x39c];
    char task2[0x664 - 0x5e4];
    char job3[0x688 - 0x664];
    char job4[0x6c8 - 0x688];
    char f6c8[0x740 - 0x6c8];
    char ind[0x864 - 0x740];
    char clcc[0x8b0 - 0x864];
    char creg[0x920 - 0x8b0];
    char cops[0x95c - 0x920];
    char f95c[4];
};

extern char ecall_state[] __asm__("d_083b7075+0xe9f");
extern char s_fmt[] __asm__("s_0835a1ec");

int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int FUN_081a2bec(void *p) __asm__("FUN_081a2bec");
int FUN_081a3494(void *p) __asm__("FUN_081a3494");
int FUN_081a23b4(void *p) __asm__("FUN_081a23b4");
int GPhoneInd_DeInit(void *ind) __asm__("FUN_08167764");
int FUN_081a1c9c(void *p) __asm__("FUN_081a1c9c");
int FUN_081a6754(void *p) __asm__("FUN_081a6754");
int GPhoneFlags_DeInit(unsigned char *f) __asm__("FUN_0816745c");
int GPhoneJob_DeInit(void *j) __asm__("FUN_081672d2");
int GPhoneTask_DeInit(void *l) __asm__("FUN_08163410");

static __inline__ char *Ecall_StateStr(struct Ecall *h)
{
    char *p = ecall_state + 7;

    StarRec_PAL_sprintf(ecall_state, s_fmt, h);
    *p++ = h->open ? 'I' : '-';
    *p++ = ' ';
    *p++ = h->req.id ? 'p' : '-';
    *p++ = h->wait ? 'W' : '-';
    *p++ = ' ';
    *p = 0;
    return ecall_state;
}

int Ecall_Destroy(struct Ecall *h) __asm__("FUN_081a1018");

int Ecall_Destroy(struct Ecall *h)
{
    int ret = 0;

    Ecall_StateStr(h);
    if (!h->open) {
        ret = -100;
    } else {
        if (h->req.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req, 1, 0);
        if (h->req2.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req2, 1, 0);
        if (h->req3.id != 0)
            GPhoneSrv_Dispatch(h->srv, &h->req3, 1, 0);
        h->open = 0;
        FUN_081a2bec(h->cops);
        FUN_081a3494(h->creg);
        FUN_081a23b4(h->clcc);
        GPhoneInd_DeInit(h->ind);
        FUN_081a1c9c(h->f6c8);
        FUN_081a6754(h->f95c);
        GPhoneFlags_DeInit(h->flags);
        GPhoneJob_DeInit(h->job);
        GPhoneJob_DeInit(h->job2);
        GPhoneJob_DeInit(h->job4);
        GPhoneTask_DeInit(h->task);
        GPhoneJob_DeInit(h->job3);
        GPhoneTask_DeInit(h->task2);
    }
    return ret;
}
