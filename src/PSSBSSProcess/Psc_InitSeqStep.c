/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct PscStep {
    unsigned short id;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
    unsigned short delay;
    unsigned int arg;
    unsigned int timeout;
};

struct PscAtJob {
    void *list;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
    const struct PscStep *step;
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    unsigned char mode;
    char pad59[0x38c - 0x59];
    unsigned int index;
    char pad390[0x39c - 0x390];
    struct PscAtJob job;
};

extern const struct PscStep psc_init_steps[] __asm__("d_083b2c05+0xd03");
extern const struct PscStep psc_init_last[] __asm__("d_083b2c05+0xcd3");

unsigned short Psc_RunStep(struct Psc *d, struct PscAtJob *job, const struct PscStep *step) __asm__("FUN_08181a64");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Psc_InitSeqStep(struct Psc *d, unsigned int status) __asm__("FUN_08181b10");

void Psc_InitSeqStep(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    unsigned char *mode = &d->mode;
    const struct PscStep *step;
    unsigned int i;

    switch (status) {
    case 0:
        i = ++d->index;
        step = &psc_init_steps[i];
        if (step->cmd != 0) {
            if (i <= 0xfd) {
                Psc_RunStep(d, &d->job, step);
                break;
            }
        }
        d->index = 0xfe;
        if (*mode != 1) {
            d->index = 0;
            Psc_RunStep(d, &d->job, psc_init_last);
        }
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
}
