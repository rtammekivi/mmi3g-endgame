/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x1cc - 0x18];
    char tasks[0x484 - 0x1cc];
    unsigned int line;
    char pad488[0x4cc - 0x488];
    char job4cc[4];
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");

void Psc_DialDone(struct Psc *d, unsigned int status) __asm__("FUN_08180d60");

void Psc_DialDone(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam p;

    switch (status) {
    case 0:
        p.type = d->line;
        GPhoneSrv_Complete(d->srv, req, &p);
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
    GPhoneTask_Trigger(d->tasks, d->job4cc);
}
