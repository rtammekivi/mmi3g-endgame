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

int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int FUN_081a588c(void *seq, char **cmds, void (*cb)(struct Mds *h), struct Mds *h, unsigned int delay, unsigned int timeout) __asm__("FUN_081a588c");
void Mds_InfoSeqDone(struct Mds *h) __asm__("FUN_08178a50");
void Mds_SmsSeqDone(struct Mds *h) __asm__("FUN_08178ab0");

void Mds_WsimSeqDone(struct Mds *h, int ok) __asm__("FUN_08178b50");

void Mds_WsimSeqDone(struct Mds *h, int ok)
{
    if (ok != 0) {
        GPhoneSrv_SetParam17(h->srv, 2);
        GPhoneSrv_SetParam7(h->srv, 2);
        FUN_081a588c(h->infoseq, Mds_InfoCmds, Mds_InfoSeqDone, h, 1000, 3000);
        FUN_081a588c(h->smsseq, Mds_SmsCmds, Mds_SmsSeqDone, h, 1000, 3000);
    }
}
