/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int val;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x58c - 0x8];
    int f58c;
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_SyncLines(struct GPhoneSrv *s) __asm__("FUN_0815bbd8");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
void Mds_SendParam(struct Mds *h, unsigned int type) __asm__("FUN_081787b4");

void Mds_SetOffline(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a464");

void Mds_SetOffline(struct Mds *d, struct GPhoneReq *req)
{
    unsigned int i = 0;

    d->f58c = req->val;
    if (d->f58c != 0) {
        for (i = 0; i < 7; i++)
            GPhoneSrv_SetLineState(d->srv, i + 1, 0);
        GPhoneSrv_SyncLines(d->srv);
    }
    GPhoneSrv_Complete(d->srv, req, 0);
    Mds_SendParam(d, 32);
}
