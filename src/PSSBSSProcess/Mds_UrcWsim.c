/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xfe8 - 0x8];
    char infoseq[0x1058 - 0xfe8];
    char smsseq[4];
};

extern char *Mds_SmsCmds[] __asm__("d_083b2c05+0x9cb");
extern char *Mds_InfoCmds[] __asm__("d_083b2c05+0x9d7");
extern const char s_08356fec[] __asm__("s_08356fec");
extern const char s_08356ff8[] __asm__("s_08356ff8");
extern const char s_08357004[] __asm__("s_08357004");
extern const char s_08357010[] __asm__("s_08357010");
extern const char s_0835701c[] __asm__("s_0835701c");
extern const char s_08357030[] __asm__("s_08357030");
extern const char s_0835703c[] __asm__("s_0835703c");
extern const char s_08357050[] __asm__("s_08357050");
extern const char s_08357060[] __asm__("s_08357060");

int GPhoneSrv_GetSignal(struct GPhoneSrv *d) __asm__("FUN_0815b3de");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mds *h), struct Mds *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mds_InfoSeqDone(struct Mds *h) __asm__("FUN_08178a50");
void Mds_SmsSeqDone(struct Mds *h) __asm__("FUN_08178ab0");

void Mds_UrcWsim(struct Mds *h, char **line, int *status) __asm__("FUN_0817ad90");

void Mds_UrcWsim(struct Mds *h, char **line, int *status)
{
    unsigned int oldSim;
    unsigned int oldReg;
    unsigned int reg = 0;
    unsigned int sim = 0;

    oldSim = GPhoneSrv_GetSignal(h->srv);
    oldReg = GPhoneSrv_GetState(h->srv);
    if (GPhoneParse_Literal(line, status, s_08356fec) != 0)
        ;
    else if (GPhoneParse_Literal(line, status, s_08356ff8) != 0)
        sim = 4;
    else if (GPhoneParse_Literal(line, status, s_08357004) != 0)
        sim = 1;
    else if (GPhoneParse_Literal(line, status, s_08357010) != 0) {
        sim = 2;
        reg = 0;
    } else if (GPhoneParse_Literal(line, status, s_0835701c) != 0) {
        sim = 2;
        reg = 5;
    } else if (GPhoneParse_Literal(line, status, s_08357030) != 0) {
        sim = 2;
        reg = 7;
    } else if (GPhoneParse_Literal(line, status, s_0835703c) != 0) {
        sim = 2;
        reg = 3;
    } else if (GPhoneParse_Literal(line, status, s_08357050) != 0) {
        sim = 2;
        reg = 2;
    } else if (GPhoneParse_Literal(line, status, s_08357060) != 0) {
        sim = 3;
        reg = 2;
    }
    GPhoneSrv_SetParam17(h->srv, sim);
    GPhoneSrv_SetParam7(h->srv, reg);
    if (reg != oldReg && reg == 2)
        FUN_081a588c(h->infoseq, Mds_InfoCmds, Mds_InfoSeqDone, h, 1000, 3000);
    if (sim != oldSim && sim == 3)
        FUN_081a588c(h->smsseq, Mds_SmsCmds, Mds_SmsSeqDone, h, 1000, 3000);
}
