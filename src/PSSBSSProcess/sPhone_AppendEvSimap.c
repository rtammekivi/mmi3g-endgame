/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SimapState {
    unsigned int devId : 8;
    unsigned int sapRole : 2;
    unsigned int conState : 1;
    unsigned int linkChCause : 5;
};

struct PhoneEvent {
    char pad00[0x14];
    struct SimapState simap;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendEvSimap(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081371cc");

extern const char fmt_simap[] __asm__("s_0832de10");
extern const char tmpl_simap[] __asm__("s_0832de48");
extern const char id_state[] __asm__("s_0831cefc");

int sPhone_AppendEvSimap(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    char fmt[56];
    char buf[52];

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        memcpy(fmt, fmt_simap, 55);
        memcpy(buf, tmpl_simap, 51);
        StarRec_PAL_sprintf(buf, fmt, ev->simap.devId, ev->simap.sapRole, ev->simap.conState, ev->simap.linkChCause);
        if (GCFStruct_AppendStringFV(gcf, id_state, buf) != 0)
            ret = 1;
    }
    return ret;
}
