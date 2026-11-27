/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneClir {
    unsigned int status;
    int mode;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PhoneClir *clir;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvClir(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08138128");

extern const char sss_inactive[] __asm__("s_0832e2f0");
extern const char sss_active[] __asm__("s_0832e308");
extern const char sss_tempRestricted[] __asm__("s_0832e320");
extern const char sss_tempAllowed[] __asm__("s_0832e340");
extern const char sss_unknown[] __asm__("s_0832e35c");
extern const char clir_invoke[] __asm__("s_08328f14");
extern const char clir_suppress[] __asm__("s_08328f48");
extern const char clir_dependant[] __asm__("s_08328f2c");
extern const char id_status[] __asm__("s_08320578");
extern const char id_mode[] __asm__("s_0831c054");

int sPhone_AppendEvClir(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct PhoneClir *c;
    const char *st;
    const char *m;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        c = ev->clir;
        switch (c->status) {
        case 0:
            st = sss_inactive;
            break;
        case 1:
            st = sss_active;
            break;
        case 3:
            st = sss_tempRestricted;
            break;
        case 4:
            st = sss_tempAllowed;
            break;
        default:
            st = sss_unknown;
        }
        switch (c->mode) {
        case 1:
            m = clir_invoke;
            break;
        case 2:
            m = clir_suppress;
            break;
        default:
            m = clir_dependant;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, st) != 0)
            ret = 1;
        else if (GCFStruct_AppendIdentFV(gcf, id_mode, m) != 0)
            ret = 1;
    }
    return ret;
}
