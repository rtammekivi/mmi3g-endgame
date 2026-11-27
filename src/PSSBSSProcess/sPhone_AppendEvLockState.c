/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvLockState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137058");

extern const char lock_undefined[] __asm__("s_0831b814");
extern const char lock_unlocked[] __asm__("s_083261e4");
extern const char lock_pin[] __asm__("s_08326200");
extern const char lock_pin2[] __asm__("s_08326214");
extern const char lock_puk[] __asm__("s_0832622c");
extern const char lock_puk2[] __asm__("s_08326240");
extern const char lock_pukBlocked[] __asm__("s_08326258");
extern const char lock_puk2Blocked[] __asm__("s_08326274");
extern const char id_lockState[] __asm__("s_0831b624");

int sPhone_AppendEvLockState(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        switch (ev->value) {
        case 1:
            v = lock_undefined;
            break;
        case 2:
            v = lock_unlocked;
            break;
        case 3:
            v = lock_pin;
            break;
        case 4:
            v = lock_pin2;
            break;
        case 5:
            v = lock_puk;
            break;
        case 6:
            v = lock_puk2;
            break;
        case 7:
            v = lock_pukBlocked;
            break;
        case 8:
            v = lock_puk2Blocked;
            break;
        case 9:
            v = lock_undefined;
            break;
        default:
            v = lock_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_lockState, v) != 0)
            ret = 1;
    }
    return ret;
}
