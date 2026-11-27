/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct PscJob {
    void *list;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x49c - 0x1cc];
    int f49c;
    char pad4a0[0x1034 - 0x4a0];
    int f1034;
};

int GPhoneTask_GetCurrent(void *l, struct PscJob **out) __asm__("FUN_08163820");
int GPhoneTask_Remove(void *l, struct PscJob *job, unsigned int delay) __asm__("FUN_08163518");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Psc_Req4f(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_0818373c");

void Psc_Req4f(struct Psc *d, struct GPhoneReq *req)
{
    struct PscJob *job;

    d->f1034 = 1;
    GPhoneTask_GetCurrent(d->tasks, &job);
    if (job != 0) {
        GPhoneTask_Remove(d->tasks, job, 0);
        job->list = 0;
        d->f49c = 0;
    }
    GPhoneSrv_Complete(d->srv, req, 0);
}
