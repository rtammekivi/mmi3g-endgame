/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvClip(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08138288");

extern const char sss_inactive[] __asm__("s_0832e2f0");
extern const char sss_active[] __asm__("s_0832e308");
extern const char sss_unknown[] __asm__("s_0832e35c");
extern const char id_status[] __asm__("s_08320578");

int sPhone_AppendEvClip(void *gcf, struct PhoneEvent *ev)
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
            v = sss_inactive;
            break;
        case 1:
            v = sss_active;
            break;
        default:
            v = sss_unknown;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, v) != 0)
            ret = 1;
    }
    return ret;
}
