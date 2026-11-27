/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned int storage;
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x394 - 0x1cc];
    unsigned int step;
    char pad398[0x410 - 0x398];
    struct PscAtJob job;
    char pad41c[0x420 - 0x41c];
    char cmd[0x488 - 0x420];
    int f488;
    char pad48c[0x10c3 - 0x48c];
    unsigned char features;
};

extern const char s_ppbl[] __asm__("s_08357bac");

const char *Psc_StorageName(unsigned int storage) __asm__("FUN_08180794");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Psc_PbLoadStep(void *d, unsigned int status) __asm__("FUN_081813b0");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_PbLoad(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182ad4");

void Psc_PbLoad(struct Psc *d, struct GPhoneReq *req)
{
    const char *name = Psc_StorageName(req->storage);

    if (name[0] == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
    } else if ((d->features & 1) == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    } else if (d->job.list == 0 && d->step == 0) {
        StarRec_PAL_sprintf(d->cmd, s_ppbl, name);
        d->job.cb = Psc_PbLoadStep;
        d->f488 = 0;
        d->job.cmd = d->cmd;
        GPhoneTask_Add(d->tasks, &d->job, 10, 0, 3000);
    }
}
