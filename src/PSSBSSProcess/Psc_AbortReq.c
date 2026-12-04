/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct PscReq {
    int id;
    int code;
    char pad8[0x88 - 0x8];
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    int pad8;
    struct PscReq req;
    struct PscReq req2;
    char pad11c[0x1cc - 0x11c];
    char tasks[0x39c - 0x1cc];
    struct PscAtJob job;
    char pad3a8[0x410 - 0x3a8];
    struct PscAtJob job2;
};

extern const char s_ppblEnd[] __asm__("s_08357c7c");
extern const char s_cr[] __asm__("d_08357c8b+1");

int GPhoneTask_Remove(void *l, void *job, unsigned int delay) __asm__("FUN_08163518");
unsigned char *Psc_GetResp(struct Psc *d, void *job) __asm__("FUN_0818368c");
int Psc_SendMsg(struct Psc *d, unsigned char *f, unsigned short type, unsigned char len, const void *data) __asm__("FUN_08186a24");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, void *req, int status, int arg) __asm__("FUN_0815b850");

void Psc_AbortReq(struct Psc *d, struct GPhoneReq *r) __asm__("FUN_08186c68");

void Psc_AbortReq(struct Psc *d, struct GPhoneReq *r)
{
    struct PscReq *cur = &d->req;
    int zero = 0;
    unsigned char *f;

    if (r->arg == cur->id) {
        if (d->job.state == 3) {
            f = Psc_GetResp(d, 0);
            Psc_SendMsg(d, f, 1, 1, s_cr);
        } else {
            if (d->job.state != 0) {
                GPhoneTask_Remove(d->tasks, &d->job, 0);
                d->job.state = zero;
                __asm__ volatile ("" : : "r" (zero));
            }
            GPhoneSrv_Dispatch(d->srv, cur, 1, 0);
        }
    } else if (r->arg == d->req2.id) {
        if (d->req2.code == 85) {
            if (d->job2.state == 3) {
                f = Psc_GetResp(d, 0);
                Psc_SendMsg(d, f, 1, 1, s_cr);
            } else if (d->job2.state != 0) {
                GPhoneTask_Remove(d->tasks, &d->job2, 0);
                d->job2.state = zero;
                GPhoneSrv_Dispatch(d->srv, &d->req2, 1, 0);
            } else {
                f = Psc_GetResp(d, 0);
                Psc_SendMsg(d, f, 1, 14, s_ppblEnd);
            }
        } else {
            if (d->job2.state == 3) {
                f = Psc_GetResp(d, 0);
                Psc_SendMsg(d, f, 1, 1, s_cr);
            } else {
                if (d->job2.state != 0) {
                    GPhoneTask_Remove(d->tasks, &d->job2, 0);
                    d->job2.state = zero;
                }
                GPhoneSrv_Dispatch(d->srv, &d->req2, 1, 0);
            }
        }
    } else
        GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
