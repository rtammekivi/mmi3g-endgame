/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct PscStep;

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1cc - 0x8];
    char tasks[0x398 - 0x1cc];
    int f398;
    char pad39c[0x4a0 - 0x39c];
    struct PscAtJob cind;
    char pad4ac[0x4cc - 0x4ac];
    struct PscAtJob clcc;
    char pad4d8[0x4fc - 0x4d8];
    struct PscAtJob cops;
    char pad508[0x540 - 0x508];
    struct PscAtJob cpbs;
    char pad54c[0x550 - 0x54c];
    struct PscAtJob cpin;
    char pad55c[0x560 - 0x55c];
    struct PscAtJob csq;
    char pad56c[0x570 - 0x56c];
    struct PscAtJob ind;
    char pad57c[0x584 - 0x57c];
    struct PscAtJob creg;
    char pad590[0x10d2 - 0x590];
    unsigned char pollSeq;
    unsigned char pollInd;
    unsigned char pollCpin;
    unsigned char pollCreg;
    unsigned char pollCind;
    unsigned char pollClcc;
    unsigned char pollCops;
    unsigned char pollCsq;
    unsigned char pad10da;
    unsigned char pollCpbs;
    char pad10dc[0x10f0 - 0x10dc];
    struct PscAtJob seq;
};

extern const struct PscStep psc_poll_steps[] __asm__("d_083b2c05+0x15fb");
extern char s_08357d14[] __asm__("s_08357d14");
extern char s_083578dc[] __asm__("s_083578dc");
extern char s_08357d20[] __asm__("s_08357d20");
extern char s_083578d0[] __asm__("s_083578d0");
extern char s_08357d2c[] __asm__("s_08357d2c");
extern char s_08357d38[] __asm__("s_08357d38");
extern char s_08357828[] __asm__("s_08357828");
extern char s_08357b34[] __asm__("s_08357b34");

int GPhoneTask_Add(void *l, void *job, unsigned int arg, unsigned int delay, unsigned int timeout) __asm__("FUN_08163438");
int GPhoneTask_Remove(void *l, void *job, unsigned int delay) __asm__("FUN_08163518");
int GPhoneTask_Trigger(void *l, void *job) __asm__("FUN_08163862");
int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
unsigned short Psc_RunStep(struct Psc *d, struct PscAtJob *job, const struct PscStep *step) __asm__("FUN_08181a64");
void Psc_CindPollDone(void *d, unsigned int status) __asm__("FUN_08181008");
void Psc_ClccPollDone(void *d, unsigned int status) __asm__("FUN_08181054");
void Psc_CopsPollDone(void *d, unsigned int status) __asm__("FUN_0818112c");
void Psc_CpbsPollDone(void *d, unsigned int status) __asm__("FUN_08181178");
void Psc_CpinPollDone(void *d, unsigned int status) __asm__("FUN_08181468");
void Psc_CregPollDone(void *d, unsigned int status) __asm__("FUN_081815bc");
void Psc_CsqPollDone(void *d, unsigned int status) __asm__("FUN_08181628");
void Psc_IndPollDone(void *d, unsigned int status) __asm__("FUN_081817d4");

void Psc_UpdatePolls(struct Psc *d) __asm__("FUN_08186f6c");

void Psc_UpdatePolls(struct Psc *d)
{
    if (d->pollSeq == 0 && (d->seq.state == 1 || d->seq.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->seq, 0);
        d->seq.state = 0;
    }
    if (d->pollInd == 0 && (d->ind.state == 1 || d->ind.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->ind, 0);
        d->ind.state = 0;
    }
    if (d->pollCpin == 0 && (d->cpin.state == 1 || d->cpin.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->cpin, 0);
        d->cpin.state = 0;
    }
    if (d->pollCreg == 0 && (d->creg.state == 1 || d->creg.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->creg, 0);
        d->creg.state = 0;
    }
    if (d->pollCind == 0 && (d->cind.state == 1 || d->cind.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->cind, 0);
        d->cind.state = 0;
    }
    if (d->pollClcc == 0 && (d->clcc.state == 1 || d->clcc.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->clcc, 0);
        d->clcc.state = 0;
    }
    if (d->pollCsq == 0 && (d->csq.state == 1 || d->csq.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->csq, 0);
        d->csq.state = 0;
    }
    if (d->pollCops == 0 && (d->cops.state == 1 || d->cops.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->cops, 0);
        d->cops.state = 0;
    }
    if (d->pollCpbs == 0 && (d->cpbs.state == 1 || d->cpbs.state == 2)) {
        GPhoneTask_Remove(d->tasks, &d->cpbs, 0);
        d->cpbs.state = 0;
    }
    if (d->pollSeq == 1) {
        if (d->seq.state == 0 || d->seq.state == 5)
            Psc_RunStep(d, &d->seq, psc_poll_steps);
        GPhoneTask_Trigger(d->tasks, &d->seq);
    }
    if (d->pollInd == 1) {
        if (d->ind.state == 0 || d->ind.state == 5) {
            d->ind.state = 0;
            d->ind.cmd = s_08357d14;
            d->ind.cb = Psc_IndPollDone;
            GPhoneTask_Add(d->tasks, &d->ind, 500, 0, 3000);
        }
        GPhoneTask_Trigger(d->tasks, &d->ind);
    }
    if (d->pollCpin == 1) {
        if (d->cpin.state == 0 || d->cpin.state == 5) {
            d->cpin.state = 0;
            d->cpin.cmd = s_083578dc;
            d->cpin.cb = Psc_CpinPollDone;
            GPhoneTask_Add(d->tasks, &d->cpin, 300, 0, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->cpin);
    }
    if (d->pollCreg == 1) {
        if (d->creg.state == 0 || d->creg.state == 5) {
            d->creg.state = 0;
            d->creg.cmd = s_08357d20;
            d->creg.cb = Psc_CregPollDone;
            GPhoneTask_Add(d->tasks, &d->creg, 100, 0, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->creg);
    }
    if (d->pollCind == 1) {
        if (d->cind.state == 0 || d->cind.state == 5) {
            d->cind.state = 0;
            d->cind.cmd = s_083578d0;
            d->cind.cb = Psc_CindPollDone;
            GPhoneTask_Add(d->tasks, &d->cind, 300, 5000, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->cind);
    }
    if (d->pollClcc == 1) {
        if (d->clcc.state == 0 || d->clcc.state == 5) {
            d->clcc.state = 0;
            d->clcc.cmd = s_08357d2c;
            d->clcc.cb = Psc_ClccPollDone;
            GPhoneTask_Add(d->tasks, &d->clcc, 500, 0, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->clcc);
    }
    if (d->pollCsq == 1) {
        if (d->csq.state == 0 || d->csq.state == 5) {
            d->csq.state = 0;
            d->csq.cmd = s_08357d38;
            d->csq.cb = Psc_CsqPollDone;
            GPhoneTask_Add(d->tasks, &d->csq, 10, 60000, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->csq);
    }
    if (d->pollCops == 1) {
        if (d->cops.state == 0 || d->cops.state == 5) {
            d->cops.state = 0;
            d->cops.cmd = s_08357828;
            d->cops.cb = Psc_CopsPollDone;
            GPhoneTask_Add(d->tasks, &d->cops, 1000, 15000, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->cops);
    }
    if (d->pollCpbs == 1) {
        if ((d->cpbs.state == 0 || d->cpbs.state == 5) && GPhoneSrv_GetSignal(d->srv) != 3) {
            d->f398 = d->cpbs.state = 0;
            d->cpbs.cmd = s_08357b34;
            d->cpbs.cb = Psc_CpbsPollDone;
            GPhoneTask_Add(d->tasks, &d->cpbs, 1, 0, 2000);
        }
        GPhoneTask_Trigger(d->tasks, &d->cpbs);
    }
}
