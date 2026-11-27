/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvSimState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137824");

extern const char sim_undefined[] __asm__("s_08324b24");
extern const char sim_noSim[] __asm__("s_08326658");
extern const char sim_inserted[] __asm__("s_08326670");
extern const char sim_error[] __asm__("s_08326688");
extern const char sim_ready[] __asm__("s_083266a0");
extern const char id_simState[] __asm__("s_08321600");

int sPhone_AppendEvSimState(void *gcf, struct PhoneEvent *ev)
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
            v = sim_noSim;
            break;
        case 2:
            v = sim_inserted;
            break;
        case 4:
            v = sim_error;
            break;
        case 3:
            v = sim_ready;
            break;
        case 5:
            v = sim_ready;
            break;
        default:
            v = sim_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_simState, v) != 0)
            ret = 1;
    }
    return ret;
}
