/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvPowerState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137690");

extern const char pwr_undefined[] __asm__("s_0831ce64");
extern const char pwr_init[] __asm__("s_0832de7c");
extern const char pwr_off[] __asm__("s_08326470");
extern const char pwr_on[] __asm__("s_083264a8");
extern const char pwr_switchingOff[] __asm__("s_08326450");
extern const char pwr_switchingOn[] __asm__("s_08326488");
extern const char pwr_error[] __asm__("s_083264bc");
extern const char id_powerState[] __asm__("s_0831cc68");

int sPhone_AppendEvPowerState(void *gcf, struct PhoneEvent *ev)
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
            v = pwr_init;
            break;
        case 3:
            v = pwr_off;
            break;
        case 5:
            v = pwr_on;
            break;
        case 2:
            v = pwr_switchingOff;
            break;
        case 4:
            v = pwr_switchingOn;
            break;
        case 6:
            v = pwr_error;
            break;
        default:
            v = pwr_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_powerState, v) != 0)
            ret = 1;
    }
    return ret;
}
