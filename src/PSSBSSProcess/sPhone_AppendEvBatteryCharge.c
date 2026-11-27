/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneEvent {
    char pad00[0x14];
    int level;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sPhone_AppendEvBatteryCharge(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081372d8");

extern const char id_level[] __asm__("s_0831d464");

int sPhone_AppendEvBatteryCharge(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else if (GCFStruct_AppendIntFV(gcf, id_level, ev->level) != 0)
        ret = 1;
    return ret;
}
