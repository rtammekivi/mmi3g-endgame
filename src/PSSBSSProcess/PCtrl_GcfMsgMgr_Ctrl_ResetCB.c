/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Phone {
    char pad0[0xb8];
    int fb8;
    int fbc;
    int fc0;
    int fc4;
    int fc8;
    int fcc;
    int fd0;
    int fd4;
    int fd8;
    int fdc;
    int fe0;
    int fe4;
    int fe8;
    int fec;
    int ff0;
    int ff4;
    int ff8;
    int ffc;
    int f100;
    int f104;
    int f108[4];
    int f118[4];
    int f128;
    char pad12c[0x14c - 0x12c];
};

struct PCtrl {
    void *owner;
    char pad4[0xc - 4];
    int busy;
    void *mutex;
    unsigned int nPhones;
    struct PCtrl_Phone *phones;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void PCtrl_GcfMsgMgr_Ctrl_ResetCB(struct PCtrl *pc, unsigned int execType) __asm__("FUN_08141098");

extern const char msg_rsExecType[] __asm__("s_08336e18");
extern const char msg_rsWait[] __asm__("s_08336e58");
extern const char msg_rsSignal[] __asm__("s_08336ea8");

void PCtrl_GcfMsgMgr_Ctrl_ResetCB(struct PCtrl *pc, unsigned int execType)
{
    unsigned int i = 0;
    int j;

    if (pc == 0)
        return;
    if (execType > 2) {
        CDispatcher_SendError2Router(pc->owner, msg_rsExecType);
        return;
    }
    for (; i < pc->nPhones; i++) {
        pc->phones[i].fb8 = 0;
        for (j = 0; j < 2; j++) {
            pc->phones->f118[j] = -1;
            pc->phones->f108[j] = -1;
        }
        pc->phones[i].f128 = -1;
        pc->phones[i].f104 = -1;
        pc->phones[i].ff8 = 0;
        pc->phones[i].ffc = 0;
        pc->phones[i].fc0 = 0;
        pc->phones[i].fbc = 0;
        pc->phones[i].fc4 = 0;
        pc->phones[i].fcc = 0;
        pc->phones[i].fc8 = 0;
        pc->phones[i].fd0 = 0;
        pc->phones[i].fd4 = 0;
        pc->phones[i].fd8 = 0;
        pc->phones[i].fdc = 3;
        pc->phones[i].fe0 = 0;
        pc->phones[i].fe4 = 0;
        pc->phones[i].fe8 = 0;
        pc->phones[i].fec = 0;
        pc->phones[i].ff0 = 0;
        pc->phones[i].ff4 = 0;
    }
    if (StarRec_PAL_MutexWait(pc->mutex) != 0) {
        CDispatcher_SendError2Router(pc->owner, msg_rsWait);
        return;
    }
    pc->busy = 0;
    if (StarRec_PAL_MutexSignal(pc->mutex) != 0)
        CDispatcher_SendError2Router(pc->owner, msg_rsSignal);
}
