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
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhonePb_CpbsTest(struct GPhonePb *p, void *cb) __asm__("FUN_081a4010");
void GPhonePb_SelectDone(void) __asm__("FUN_081a4ee4");

void GPhonePb_Select(struct GPhonePb *p, struct GPhoneReq *req) __asm__("FUN_081a4090");

void GPhonePb_Select(struct GPhonePb *p, struct GPhoneReq *req)
{
    int s = GPhoneSrv_GetSignal(p->srv);
    if (s != 3 && s != 5)
        GPhoneSrv_Dispatch(p->srv, req, 3, 0);
    else if (GPhoneJob_GetState(p->job) == 0) {
        if (p->req == 0) {
            p->req = req;
            p->busy = 0;
            StarRec_PAL_memset(p->list, 0, sizeof p->list);
        } else if (p->busy)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
        if (GPhonePb_CpbsTest(p, GPhonePb_SelectDone) != 0)
            GPhoneSrv_Dispatch(p->srv, req, 5, 0);
    }
    if (req->id == 0)
        p->req = 0;
}
