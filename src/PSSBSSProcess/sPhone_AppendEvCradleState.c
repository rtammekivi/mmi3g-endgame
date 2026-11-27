/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    unsigned int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvCradleState(void *gcf, struct PhoneEvent *ev) __asm__("FUN_0813798c");

extern const char cs_connected[] __asm__("s_0832673c");
extern const char cs_notConnected[] __asm__("s_08326758");
extern const char cs_attached[] __asm__("s_08326778");
extern const char cs_undefined[] __asm__("s_08324bec");
extern const char id_cradleState[] __asm__("s_08323758");

int sPhone_AppendEvCradleState(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        switch (ev->value) {
        case 2:
            v = cs_connected;
            break;
        case 1:
            v = cs_notConnected;
            break;
        case 3:
            v = cs_attached;
            break;
        default:
            v = cs_undefined;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_cradleState, v) != 0)
            ret = 1;
    }
    return ret;
}
