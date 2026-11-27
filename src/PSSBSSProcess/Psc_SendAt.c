/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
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
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void Psc_AtReqDone(void *d, unsigned int status) __asm__("FUN_08180ea8");
int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");

void Psc_SendAt(struct Psc *d, struct GPhoneReq *req) __asm__("FUN_08181f4c");

void Psc_SendAt(struct Psc *d, struct GPhoneReq *req)
{
    char *cmd = req->arg;

    if (cmd == 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
    } else if (d->job.list == 0) {
        d->job.cmd = cmd;
        d->job.cb = Psc_AtReqDone;
        GPhoneTask_Add(d->tasks, &d->job, 1000, 0, 60000);
    }
}
