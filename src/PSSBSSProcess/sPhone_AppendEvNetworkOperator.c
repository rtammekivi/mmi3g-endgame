/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetworkOperator {
    int mode;
    char pad04[0x08 - 0x04];
    char code[0x10 - 0x08];
    char name[0x2b - 0x10];
    char shortName[1];
};

struct PhoneEvent {
    char pad00[0x14];
    struct NetworkOperator *op;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvNetworkOperator(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137100");

extern const char id_code[] __asm__("s_0831eb5c");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char id_shortName[] __asm__("s_08320f4c");
extern const char mode_auto[] __asm__("s_0831ec6c");
extern const char mode_manu[] __asm__("s_0831ec84");
extern const char mode_deregister[] __asm__("s_0831ec9c");
extern const char mode_manuAuto[] __asm__("s_0831ecbc");
extern const char mode_undefined[] __asm__("s_083211b0");
extern const char id_mode[] __asm__("s_0831c054");

int sPhone_AppendEvNetworkOperator(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct NetworkOperator *op;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        op = ev->op;
        if (GCFStruct_AppendStringFV(gcf, id_code, op->code) != 0
            || GCFStruct_AppendStringFV(gcf, id_name, op->name) != 0
            || GCFStruct_AppendStringFV(gcf, id_shortName, op->shortName) != 0)
            ret = 1;
        else {
            switch (op->mode) {
            case 0:
                v = mode_auto;
                break;
            case 1:
                v = mode_manu;
                break;
            case 2:
                v = mode_deregister;
                break;
            case 3:
                v = mode_manuAuto;
                break;
            case 4:
                v = mode_undefined;
                break;
            default:
                v = mode_auto;
            }
            if (GCFStruct_AppendIdentFV(gcf, id_mode, v) != 0)
                ret = 1;
        }
    }
    return ret;
}
