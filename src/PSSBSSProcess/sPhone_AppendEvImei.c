/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    const char *data;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int sPhone_AppendEvImei(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081387dc");

extern const char id_data[] __asm__("s_08319654");

int sPhone_AppendEvImei(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else if (GCFStruct_AppendStringFV(gcf, id_data, ev->data) != 0)
        ret = 1;
    return ret;
}
