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
    char pad10c[0x124 - 0x10c];
    struct GPhoneReq *req;
    short count;
    char items[0x164 - 0x12a];
};

int *GPhoneSrv_GetInfo(void *s) __asm__("FUN_0815b360");
int GPhoneSrv_Complete(void *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void GPhonePb_ReadDone(struct GPhonePb *p, unsigned int res) __asm__("FUN_081a4f64");

void GPhonePb_ReadDone(struct GPhonePb *p, unsigned int res)
{
    struct GPhoneReq *req;
    short *list;
    p->failed = res != 0;
    req = p->req;
    list = &p->count;
    if (req == 0)
        return;
    switch (res) {
    case 0:
        GPhoneSrv_Complete(p->srv, req, list);
        break;
    case 1:
        if (*GPhoneSrv_GetInfo(p->srv) == 3 && *list != 0)
            GPhoneSrv_Complete(p->srv, p->req, list);
        else
            GPhoneSrv_Dispatch(p->srv, p->req, 3, 0);
        break;
    case 2:
        if (*list != 0)
            GPhoneSrv_Complete(p->srv, req, list);
        else
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(p->srv, p->req, 5, 0);
        break;
    }
    p->req = 0;
}
