/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvLocalSimState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081378a0");

extern const char lsim_noSim[] __asm__("s_083266b8");
extern const char lsim_inserted[] __asm__("s_083266d4");
extern const char lsim_undefined[] __asm__("s_08324b84");
extern const char id_localSimState[] __asm__("s_083216d0");

int sPhone_AppendEvLocalSimState(void *gcf, struct PhoneEvent *ev)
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
            v = lsim_noSim;
            break;
        case 2:
            v = lsim_inserted;
            break;
        default:
            v = lsim_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_localSimState, v) != 0)
            ret = 1;
    }
    return ret;
}
