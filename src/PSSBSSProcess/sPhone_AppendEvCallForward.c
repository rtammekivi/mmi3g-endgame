/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCallForward {
    unsigned int status;
    unsigned int reason;
    unsigned int callClass;
    char number[0xb0 - 0x0c];
    int type;
    int time;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PhoneCallForward *cf;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int sPhone_AppendEvCallForward(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081383e8");

extern const char sss_inactive[] __asm__("s_0832e2f0");
extern const char sss_active[] __asm__("s_0832e308");
extern const char sss_tempRestricted[] __asm__("s_0832e320");
extern const char sss_tempAllowed[] __asm__("s_0832e340");
extern const char sss_unknown[] __asm__("s_0832e35c");
extern const char rsn_uncond[] __asm__("s_08329644");
extern const char rsn_busy[] __asm__("s_08329660");
extern const char rsn_noReply[] __asm__("s_08329678");
extern const char rsn_noReach[] __asm__("s_08329694");
extern const char rsn_allCond[] __asm__("s_083296c8");
extern const char rsn_all[] __asm__("s_083296b0");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char cls_voice[] __asm__("s_0831b3bc");
extern const char cls_data[] __asm__("s_0831b3d4");
extern const char cls_fax[] __asm__("s_0831b3ec");
extern const char cls_sms[] __asm__("s_0831b400");
extern const char cls_dataCircuitSync[] __asm__("s_0831b414");
extern const char cls_dataCircuitAsync[] __asm__("s_0831b438");
extern const char cls_dedPacketAccess[] __asm__("s_0831b45c");
extern const char cls_dedPadAccess[] __asm__("s_0831b480");
extern const char id_status[] __asm__("s_08320578");
extern const char id_reason[] __asm__("s_08318ea0");
extern const char id_class[] __asm__("s_0831b10c");
extern const char id_number[] __asm__("s_08319010");
extern const char id_type[] __asm__("s_0831b018");
extern const char id_time[] __asm__("s_0832958c");

int sPhone_AppendEvCallForward(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct PhoneCallForward *c;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        c = ev->cf;
        switch (c->status) {
        case 0:
            v = sss_inactive;
            break;
        case 1:
            v = sss_active;
            break;
        case 3:
            v = sss_tempRestricted;
            break;
        case 4:
            v = sss_tempAllowed;
            break;
        default:
            v = sss_unknown;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, v) != 0)
            ret = 1;
        switch (c->reason) {
        case 0:
            v = rsn_uncond;
            break;
        case 1:
            v = rsn_busy;
            break;
        case 2:
            v = rsn_noReply;
            break;
        case 3:
            v = rsn_noReach;
            break;
        case 4:
            v = rsn_all;
            break;
        case 5:
            v = rsn_allCond;
            break;
        default:
            v = d_0830d8e2 + 2;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_reason, v) != 0)
            ret = 1;
        switch (c->callClass) {
        case 1:
            v = cls_voice;
            break;
        case 2:
            v = cls_data;
            break;
        case 4:
            v = cls_fax;
            break;
        case 8:
            v = cls_sms;
            break;
        case 16:
            v = cls_dataCircuitSync;
            break;
        case 32:
            v = cls_dataCircuitAsync;
            break;
        case 64:
            v = cls_dedPacketAccess;
            break;
        case 128:
            v = cls_dedPadAccess;
            break;
        default:
            v = cls_voice;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_class, v) != 0)
            ret = 1;
        if (GCFStruct_AppendStringFV(gcf, id_number, c->number) != 0)
            ret = 1;
        else if (GCFStruct_AppendIntFV(gcf, id_type, c->type) != 0)
            ret = 1;
        else if (GCFStruct_AppendIntFV(gcf, id_time, c->time) != 0)
            ret = 1;
    }
    return ret;
}
