/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneReleaseCause {
    char pad00[0x14];
    unsigned int cause;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendExtendedReleaseCause(void *gcf, struct sPhoneReleaseCause *rc) __asm__("FUN_0813c280");

extern const char id_releaseCause[] __asm__("s_08323b40");
extern const char relcs_unknown[] __asm__("s_08324d9c");
extern const char relcs_normal[] __asm__("s_08326a24");
extern const char relcs_noLine[] __asm__("s_08326a3c");
extern const char relcs_systemBusy[] __asm__("s_08326a54");
extern const char relcs_numberBusy[] __asm__("s_08326a70");
extern const char relcs_numberNotAssigned[] __asm__("s_08326a8c");
extern const char relcs_numberNotReachable[] __asm__("s_08326ab0");
extern const char relcs_networkFailure[] __asm__("s_08326ad8");
extern const char relcs_callBarringActive[] __asm__("s_08326af8");
extern const char relcs_userNotResponding[] __asm__("s_08326b1c");
extern const char relcs_callRejected[] __asm__("s_08326b40");
extern const char relcs_numberChanged[] __asm__("s_08326b60");
extern const char relcs_numberInvalidIncomplete[] __asm__("s_08326b80");
extern const char relcs_serviceNotAvailable[] __asm__("s_08326bac");

int sPhone_AppendExtendedReleaseCause(void *gcf, struct sPhoneReleaseCause *rc)
{
    int err = 0;
    const char *s;

    if (gcf == 0)
        err = 2;
    else if (rc == 0)
        err = 2;
    else {
        s = relcs_unknown;
        switch (rc->cause) {
        case 0: s = relcs_unknown; break;
        case 1: s = relcs_normal; break;
        case 2: s = relcs_noLine; break;
        case 3: s = relcs_systemBusy; break;
        case 4: s = relcs_numberBusy; break;
        case 5: s = relcs_numberNotAssigned; break;
        case 6: s = relcs_numberNotReachable; break;
        case 7: s = relcs_networkFailure; break;
        case 8: s = relcs_callBarringActive; break;
        case 9: s = relcs_userNotResponding; break;
        case 10: s = relcs_callRejected; break;
        case 11: s = relcs_numberChanged; break;
        case 12: s = relcs_numberInvalidIncomplete; break;
        case 13: s = relcs_serviceNotAvailable; break;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_releaseCause, s) != 0)
            err = 1;
    }
    return err;
}
