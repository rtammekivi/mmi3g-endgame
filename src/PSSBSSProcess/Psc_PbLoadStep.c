/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x94 - 0x8];
    struct GPhoneReq req;
    char pada0[0xe0 - 0xa0];
    char param[0x1cc - 0xe0];
    char tasks[0x394 - 0x1cc];
    unsigned int step;
    char pad398[0x410 - 0x398];
    struct PscAtJob job;
    char pad41c[0x488 - 0x41c];
    int f488;
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_PbLoadStep(struct Psc *d, unsigned int status) __asm__("FUN_081813b0");

void Psc_PbLoadStep(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    void *param = d->param;

    switch (status) {
    case 0:
        switch (d->step) {
        case 0:
            d->job.cmd = 0;
            d->job.cb = (void (*)(void *, unsigned int))Psc_PbLoadStep;
            GPhoneTask_Add(d->tasks, &d->job, 10, 15000, 1000);
            d->step = 1;
            break;
        case 1:
            if (d->f488 != 0)
                GPhoneSrv_Complete(d->srv, req, param);
            else
                GPhoneSrv_Dispatch(d->srv, req, 5, 0);
            d->step = 0;
            break;
        }
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        d->step = 0;
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        d->step = 0;
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        d->step = 0;
        break;
    }
}
