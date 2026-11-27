/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneLineEvent {
    char pad000[0xc5c];
    const char *lineState;
    const char *cause;
    char pad0c64[0xeec - 0xc64];
    const char *instance;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendEvLineState(void *gcf, void *data) __asm__("FUN_08137bec");

extern const char id_lineState[] __asm__("s_0832e2d0");
extern const char id_instance[] __asm__("s_0832df10");
extern const char id_cause[] __asm__("s_0832e2dc");

int sPhone_AppendEvLineState(void *gcf, void *data)
{
    int ret = 0;
    struct PhoneLineEvent *ev = data;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, id_lineState, ev->lineState) != 0) ret = 1;
    else if (GCFStruct_AppendStringFV(gcf, id_instance, ev->instance) != 0) ret = 1;
    else if (GCFStruct_AppendIdentFV(gcf, id_cause, ev->cause) != 0) ret = 1;
    return ret;
}
