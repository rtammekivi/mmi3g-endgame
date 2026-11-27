/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvRegisterState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137314");

extern const char reg_notRegistered[] __asm__("s_08326368");
extern const char reg_home[] __asm__("s_08326388");
extern const char reg_searching[] __asm__("s_0832639c");
extern const char reg_denied[] __asm__("s_083263b8");
extern const char reg_roaming[] __asm__("s_083263d0");
extern const char reg_operatorDenied[] __asm__("s_083263e8");
extern const char reg_unknown[] __asm__("s_0831d940");
extern const char id_registerState[] __asm__("s_0831d72c");

int sPhone_AppendEvRegisterState(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        switch (ev->value) {
        case 0:
            v = reg_notRegistered;
            break;
        case 1:
            v = reg_home;
            break;
        case 2:
            v = reg_searching;
            break;
        case 3:
            v = reg_denied;
            break;
        case 5:
            v = reg_roaming;
            break;
        case 6:
            v = reg_operatorDenied;
            break;
        case 4:
        default:
            v = reg_unknown;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_registerState, v) != 0)
            ret = 1;
    }
    return ret;
}
