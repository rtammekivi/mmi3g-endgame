/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrl_Phone {
    int used;
    char pad04[0x4c - 0x04];
    int nIdsA;
    int nIdsB;
    char pad54[0xb8 - 0x54];
    void *svc;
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
    int ids[4];
    int f118[4];
    int f128[4];
    char btAddr[18];
};

struct PCtrl {
    void *owner;
    char pad04[0x0c - 0x04];
    int busy;
    void *mutex;
    char pad14[0x34 - 0x14];
    const char *dunGWCompName;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *m) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *m) __asm__("FUN_08048b7c");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sPCtrl_GetInstBySvcType(struct PCtrl *pc, int type, struct PCtrl_Phone **pp) __asm__("FUN_0814032c");
int PCtrl_BssHfpClose_Call(struct PCtrl *pc, int *id) __asm__("FUN_0814408c");
int PCtrl_PhoneClose_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_08144900");
int PCtrl_BssHfpDisconnect_Call(struct PCtrl *pc, struct PCtrl_Phone *inst, int *ids) __asm__("FUN_08144f48");
int PCtrl_BssSppClose_Call(struct PCtrl *pc, int *id) __asm__("FUN_08145870");
int PCtrl_BssSppDisconnect_Call(struct PCtrl *pc, struct PCtrl_Phone *inst, int *ids) __asm__("FUN_08145b64");
int PCtrl_BssSapDisconnect_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_08146184");
int PCtrl_SimServiceClose_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_081465f8");
int PCtrl_SimServiceDisconnect_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_081468e4");
int PCtrl_DmlMgrDeRegisterDmlService_Call(struct PCtrl *pc, char *btAddr, const char *svc) __asm__("FUN_081470ac");
int PCtrl_NetAccessClose_Call(struct PCtrl *pc, int *id) __asm__("FUN_08147480");
int PCtrl_PhoneDeSelectModel_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_0814774c");
int PCtrl_PhoneModemClose_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_08147b1c");
int PCtrl_ModemClose_Call(struct PCtrl *pc, struct PCtrl_Phone *inst) __asm__("FUN_081483ac");
int PCtrl_BssDunDisconnect_Call(struct PCtrl *pc, int *id) __asm__("FUN_08148598");
int PCtrl_BssDunGWDisconnect_Call(struct PCtrl *pc, int *id) __asm__("FUN_081489c8");
int PCtrl_DunGWClose_Call(struct PCtrl *pc, const char *name) __asm__("FUN_08148f28");
int PCtrl_GetServiceTypeString(int type, const char **s) __asm__("FUN_08149684");
int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Phone *inst, int svcType, int *pResult) __asm__("FUN_08140394");

extern const char msg_dcInst[] __asm__("s_08336050");
extern const char msg_dcWait[] __asm__("s_08336084");
extern const char msg_dcSignal[] __asm__("s_083360c8");
extern const char msg_dcGetInst[] __asm__("s_08336110");
extern const char msg_dcSvcId[] __asm__("s_08336144");
extern const char msg_dcSvcString[] __asm__("s_08336188");
extern const char msg_dcState[] __asm__("s_083361e4");

int sPCtrl_Disconnect(struct PCtrl *pc, struct PCtrl_Phone *inst, int svcType, int *pResult)
{
    unsigned int state = 1;
    int err = 0;
    const char *svcName = 0;
    struct PCtrl_Phone *modem;
    int i;
    int j;
    int k;

    if (pc == 0)
        err = 1;
    else if (inst == 0) {
        err = 1;
        CDispatcher_SendError2Router(pc->owner, msg_dcInst);
    } else {
        *pResult = 0;
        do {
            if (StarRec_PAL_MutexWait(pc->mutex) != 0) {
                err = 1;
                CDispatcher_SendError2Router(pc->owner, msg_dcWait);
            } else {
                if (pc->busy == 1)
                    state = 0;
                else if (pc->busy == 2)
                    state = 0;
                if (StarRec_PAL_MutexSignal(pc->mutex) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(pc->owner, msg_dcSignal);
                }
            }
            switch (state) {
            case 0:
                break;
            case 1:
                if (inst->used == 0)
                    state = 2;
                else
                    state = 6;
                break;
            case 2:
                if (inst->ff8 == -1) {
                    PCtrl_PhoneDeSelectModel_Call(pc, inst);
                    inst->f100 = 0;
                }
                state = 5;
                break;
            case 5:
                if (inst->ff8 == -1 && PCtrl_PhoneClose_Call(pc, inst) != 0)
                    err = 1;
                state = 8;
                break;
            case 6:
                if (inst->ff8 == -1) {
                    if (PCtrl_ModemClose_Call(pc, inst) != 0)
                        err = 1;
                    else {
                        modem = 0;
                        if (sPCtrl_GetInstBySvcType(pc, 4, &modem) != 0)
                            CDispatcher_SendError2Router(pc->owner, msg_dcGetInst);
                        if (modem != 0 && modem->ffc == -1 && PCtrl_PhoneModemClose_Call(pc, modem) != 0)
                            err = 1;
                    }
                }
                state = 8;
                break;
            case 8:
                state = 0;
                switch (svcType) {
                case 1:
                    state = 9;
                    break;
                case 2:
                    state = 10;
                    break;
                case 3:
                    state = 3;
                    break;
                case 4:
                    state = 16;
                    break;
                case 5:
                    state = 12;
                    break;
                case 6:
                    state = 13;
                    break;
                case 7:
                    state = 0;
                    break;
                default:
                    err = 1;
                    CDispatcher_SendError2Router(pc->owner, msg_dcSvcId);
                    break;
                }
                break;
            case 9:
                if (inst->fc0 == -1 && PCtrl_BssHfpDisconnect_Call(pc, inst, inst->ids) != 0) {
                    *pResult = 1;
                    err = 1;
                }
                state = 14;
                break;
            case 10:
                if (inst->fcc == -1 && PCtrl_BssSppDisconnect_Call(pc, inst, inst->ids) != 0) {
                    *pResult = 1;
                    err = 1;
                }
                state = 15;
                break;
            case 11:
                if (inst->fd4 == -1 && PCtrl_BssSapDisconnect_Call(pc, inst) != 0) {
                    *pResult = 1;
                    err = 1;
                }
                state = 0;
                break;
            case 12:
                if (inst->fe4 == -1 && PCtrl_BssDunDisconnect_Call(pc, inst->ids) != 0) {
                    *pResult = 1;
                    err = 1;
                }
                state = 0;
                break;
            case 13:
                if (inst->fec == -1 && PCtrl_BssDunGWDisconnect_Call(pc, inst->ids) != 0) {
                    *pResult = 1;
                    err = 1;
                }
                state = 7;
                break;
            case 3:
                if (inst->ff4 == -1 && PCtrl_SimServiceDisconnect_Call(pc, inst) != 0)
                    err = 1;
                state = 4;
                break;
            case 14:
                if (inst->fbc == -1 && PCtrl_BssHfpClose_Call(pc, inst->ids) != 0)
                    err = 1;
                state = 17;
                break;
            case 15:
                if (inst->fc8 == -1 && PCtrl_BssSppClose_Call(pc, inst->ids) != 0)
                    err = 1;
                state = 17;
                break;
            case 7:
                if (inst->fe8 == -1) {
                    if (PCtrl_DunGWClose_Call(pc, pc->dunGWCompName) != 0)
                        err = 1;
                    else if (PCtrl_NetAccessClose_Call(pc, inst->f128) != 0)
                        err = 1;
                }
                state = 0;
                break;
            case 4:
                if (inst->ff0 == -1
                    && (PCtrl_SimServiceClose_Call(pc, inst) != 0 || PCtrl_NetAccessClose_Call(pc, inst->f128) != 0))
                    err = 1;
                state = 11;
                break;
            case 16:
                if (inst->fd8 == -1) {
                    j = 0;
                    for (i = 0; i < inst->nIdsA; i++) {
                        if (PCtrl_NetAccessClose_Call(pc, &inst->ids[j]) != 0)
                            err = 1;
                        j++;
                    }
                    for (i = 0; i < inst->nIdsB; i++) {
                        if (PCtrl_NetAccessClose_Call(pc, &inst->ids[j]) != 0)
                            err = 1;
                        j++;
                    }
                }
                state = 0;
                break;
            case 17:
                if (PCtrl_GetServiceTypeString(svcType, &svcName) != 0) {
                    err = 1;
                    CDispatcher_SendError2Router(pc->owner, msg_dcSvcString);
                } else
                    PCtrl_DmlMgrDeRegisterDmlService_Call(pc, inst->btAddr, svcName);
                state = 0;
                break;
            default:
                err = 1;
                state = 0;
                CDispatcher_SendError2Router(pc->owner, msg_dcState);
                break;
            }
        } while (state != 0);
        inst->ff8 = 0;
        inst->ffc = 0;
        inst->fc0 = 0;
        inst->fbc = 0;
        inst->fc4 = 0;
        inst->fcc = 0;
        inst->fc8 = 0;
        inst->fd0 = 0;
        inst->fd4 = 0;
        inst->fd8 = 0;
        inst->fdc = 3;
        inst->fe0 = 0;
        inst->fe4 = 0;
        inst->fe8 = 0;
        inst->fec = 0;
        inst->ff0 = 0;
        inst->ff4 = 0;
        for (k = 0; k < 2; k++) {
            inst->f118[k] = 0;
            inst->ids[k] = -1;
        }
        inst->f128[0] = -1;
        inst->svc = 0;
        inst->f104 = -1;
        inst->nIdsB = 0;
        StarRec_PAL_memset(inst->btAddr, 0, 18);
    }
    return err;
}
