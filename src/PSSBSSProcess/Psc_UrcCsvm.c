/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct PscVoiceMail {
    unsigned int type;
    char number[84];
};

struct GPhoneReq {
    int id;
    int code;
    struct PscVoiceMail *arg;
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x39c - 0x18];
    struct PscAtJob job;
};

void *StarRec_PAL_memset(void *p, int c, int n) __asm__("FUN_08047174");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");

void Psc_UrcCsvm(struct Psc *d, char **p, int *status) __asm__("FUN_08185548");

void Psc_UrcCsvm(struct Psc *d, char **p, int *status)
{
    struct GPhoneReq *req = &d->req;
    unsigned int mode = 0;
    struct PscVoiceMail *vm = req->arg;

    if (d->job.state == 3 && req->code == 70) {
        if (GPhoneParse_UInt(p, status, &mode, ',') != 0) {
            GPhoneParse_QuotedString(p, status, vm->number, 81, ',');
            GPhoneParse_UInt(p, status, &vm->type, 0);
        }
        if (*status != 1)
            StarRec_PAL_memset(vm, 0, 4);
    }
}
