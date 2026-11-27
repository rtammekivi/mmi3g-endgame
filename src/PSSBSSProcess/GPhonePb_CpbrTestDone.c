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
    int used;
    int total;
    int f114;
    int f118;
    int f11c;
    int f120;
    struct GPhoneReq *req;
    char list[0x164 - 0x128];
};

int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void GPhonePb_CpbrTestDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a5018");

void GPhonePb_CpbrTestDone(struct GPhonePb *p, unsigned int res)
{
    struct GPhoneReq *req;
    p->failed = res != 0;
    req = p->req;
    if (req == 0)
        return;
    switch (res) {
    case 0:
        p->f3 = 1;
        break;
    case 1:
        if (p->total != 0) {
            p->f118 = p->total;
            p->f114 = res;
            p->f11c = 0;
            p->f120 = 0;
            p->f3 = 1;
            p->failed = 0;
        } else
            GPhoneSrv_Dispatch(p->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(p->srv, p->req, 5, 0);
        break;
    }
    if (p->req->id == 0)
        p->req = 0;
}
