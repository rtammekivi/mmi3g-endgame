/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x390 - 0x8];
    char ind[0x4b4 - 0x390];
    char clcc[0x65c - 0x4b4];
    char cops[0x698 - 0x65c];
    char cpas[0x6d4 - 0x698];
    char f6d4[0x750 - 0x6d4];
    char creg[0x9a0 - 0x750];
    char infoseq[4];
};

extern char s_cpas[] __asm__("s_08358bf0");
extern char *Mot_InfoCmds[] __asm__("d_083b2c05+0x215f");

int GPhoneSrv_GetActivity(struct GPhoneSrv *d) __asm__("FUN_0815b346");
int GPhoneSrv_GetSimState(struct GPhoneSrv *d) __asm__("FUN_0815b3aa");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneInd_QueryCIND(void *ind, int queue, int a, int b) __asm__("FUN_0816782c");
int FUN_081a23e0(void *t, int a, int b, int c, char *cmd) __asm__("FUN_081a23e0");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int GPhoneAtReq_Set(void *at, int queue, int a, int b, const char *cmd) __asm__("FUN_08167ca0");
int FUN_081a3048(void *t, int a, int b, int c) __asm__("FUN_081a3048");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int FUN_081a3538(void *t, int a) __asm__("FUN_081a3538");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mot *h), struct Mot *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mot_InfoSeqDone(struct Mot *h) __asm__("FUN_081909ac");

void Mot_InitSeqDone(struct Mot *h) __asm__("FUN_08190a20");

void Mot_InitSeqDone(struct Mot *h)
{
    int act = GPhoneSrv_GetActivity(h->srv);

    if (GPhoneSrv_GetSimState(h->srv) == 1) {
        GPhoneSrv_SetSimState(h->srv, 5);
        GPhoneInd_QueryCIND(h->ind, 1, 400, 3000);
        FUN_081a23e0(h->clcc, 1, 300, 3000, 0);
        FUN_081a2c18(h->cops, 1);
        GPhoneAtReq_Set(h->cpas, 1, 300, 3000, s_cpas);
        if (act == 1) {
            FUN_081a3048(h->f6d4, 0, 150, 3000);
        } else {
            GPhoneSrv_SetParam17(h->srv, 5);
            GPhoneSrv_SetParam7(h->srv, 2);
        }
        FUN_081a3538(h->creg, 1);
    }
    if (GPhoneSrv_GetState(h->srv) == 2)
        FUN_081a588c(h->infoseq, Mot_InfoCmds, Mot_InfoSeqDone, h, 1000, 3000);
}
