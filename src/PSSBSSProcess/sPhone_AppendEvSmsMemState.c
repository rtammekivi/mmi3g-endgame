/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvSmsMemState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081374f0");

extern const char mem_undefined[] __asm__("s_0831d0f4");
extern const char mem_free[] __asm__("s_083264d4");
extern const char mem_full[] __asm__("s_083264ec");
extern const char mem_overflow[] __asm__("s_08326504");
extern const char id_state[] __asm__("s_0831cefc");

int sPhone_AppendEvSmsMemState(void *gcf, struct PhoneEvent *ev)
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
            v = mem_undefined;
            break;
        case 1:
            v = mem_free;
            break;
        case 2:
            v = mem_full;
            break;
        case 3:
            v = mem_overflow;
            break;
        default:
            v = mem_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_state, v) != 0)
            ret = 1;
    }
    return ret;
}
