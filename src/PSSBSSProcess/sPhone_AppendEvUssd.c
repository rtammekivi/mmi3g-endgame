/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneUssd {
    int state;
    char data[0x2e0 - 0x04];
    int dcs;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PhoneUssd *ussd;
};

int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sPhone_AppendEvUssd(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08138768");

extern const char id_data[] __asm__("s_08319654");
extern const char d_0832e3a1[] __asm__("d_0832e3a1");
extern const char id_state[] __asm__("s_0831cefc");

int sPhone_AppendEvUssd(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct PhoneUssd *u;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        u = ev->ussd;
        if (GCFStruct_AppendStringFV(gcf, id_data, u->data) != 0)
            ret = 1;
        else if (GCFStruct_AppendIntFV(gcf, d_0832e3a1 + 3, u->dcs) != 0)
            ret = 1;
        else if (GCFStruct_AppendIntFV(gcf, id_state, u->state) != 0)
            ret = 1;
    }
    return ret;
}
