/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvTempState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081373a8");

extern const char temp_undefined[] __asm__("s_08324c9c");
extern const char temp_normal[] __asm__("s_083267d8");
extern const char temp_warningLow[] __asm__("s_083267f0");
extern const char temp_warningHigh[] __asm__("s_0832680c");
extern const char temp_alertLow[] __asm__("s_0832682c");
extern const char temp_alertHigh[] __asm__("s_08326848");
extern const char id_tempState[] __asm__("s_0832382c");

int sPhone_AppendEvTempState(void *gcf, struct PhoneEvent *ev)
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
            v = temp_normal;
            break;
        case 2:
            v = temp_warningLow;
            break;
        case 3:
            v = temp_warningHigh;
            break;
        case 4:
            v = temp_alertLow;
            break;
        case 5:
            v = temp_alertHigh;
            break;
        default:
            v = temp_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_tempState, v) != 0)
            ret = 1;
    }
    return ret;
}
