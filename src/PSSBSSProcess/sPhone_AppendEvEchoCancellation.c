/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvEchoCancellation(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137940");

extern const char echo_on[] __asm__("s_083265f0");
extern const char echo_off[] __asm__("s_08324abc");
extern const char id_mode[] __asm__("s_0831c054");

int sPhone_AppendEvEchoCancellation(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, id_mode, ev->value != 0 ? echo_on : echo_off) != 0)
        ret = 1;
    return ret;
}
