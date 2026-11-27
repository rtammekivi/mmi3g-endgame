/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned int storage;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct PscSeq {
    char pad0[0x14];
    unsigned int step;
    char pad18[0x20 - 0x18];
    struct PscAtJob job;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x58 - 0x8];
    struct GPhoneParam param;
    char pad94[0x1cc - 0x94];
    char tasks[0x37c - 0x1cc];
    struct PscSeq seq;
    char pad3a8[0x3ac - 0x3a8];
    char cmd[4];
};

extern const char s_cpbs[] __asm__("s_08357b9c");

const char *Psc_StorageName(unsigned int storage) __asm__("FUN_08180794");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Psc_PbSelectStep(void *d, unsigned int status) __asm__("FUN_081811fc");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_PbSelect(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08182ba0");

void Psc_PbSelect(struct Psc *d, struct GPhoneReq *req)
{
    struct GPhoneParam *param = &d->param;
    const char *name = Psc_StorageName(req->storage);
    struct PscSeq *s;

    if (name[0] == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
    } else {
        s = &d->seq;
        if (s->job.list == 0) {
            param->type = 12;
            s->step = 0;
            StarRec_PAL_sprintf(d->cmd, s_cpbs, name);
            s->job.cmd = d->cmd;
            s->job.cb = Psc_PbSelectStep;
            GPhoneTask_Add(d->tasks, &d->seq.job, 10, 0, 3000);
        }
    }
}
