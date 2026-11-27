/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int value;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvModel(void *gcf, struct PhoneEvent *ev) __asm__("FUN_0813700c");

extern const char val_modelSet[] __asm__("s_0832ddd4");
extern const char val_modelUnset[] __asm__("s_0832ddec");
extern const char id_modelState[] __asm__("s_0832de04");

int sPhone_AppendEvModel(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else if (GCFStruct_AppendIdentFV(gcf, id_modelState, ev->value == 1 ? val_modelSet : val_modelUnset) != 0)
        ret = 1;
    return ret;
}
