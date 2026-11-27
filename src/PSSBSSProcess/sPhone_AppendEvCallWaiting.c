/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneCallWaiting {
    unsigned int status;
    unsigned int callClass;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PhoneCallWaiting *cw;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvCallWaiting(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081382dc");

extern const char sss_inactive[] __asm__("s_0832e2f0");
extern const char sss_active[] __asm__("s_0832e308");
extern const char sss_tempRestricted[] __asm__("s_0832e320");
extern const char sss_tempAllowed[] __asm__("s_0832e340");
extern const char sss_unknown[] __asm__("s_0832e35c");
extern const char cls_voice[] __asm__("s_0831b3bc");
extern const char cls_data[] __asm__("s_0831b3d4");
extern const char cls_fax[] __asm__("s_0831b3ec");
extern const char cls_sms[] __asm__("s_0831b400");
extern const char cls_dataCircuitSync[] __asm__("s_0831b414");
extern const char cls_dataCircuitAsync[] __asm__("s_0831b438");
extern const char cls_dedPacketAccess[] __asm__("s_0831b45c");
extern const char cls_dedPadAccess[] __asm__("s_0831b480");
extern const char id_status[] __asm__("s_08320578");
extern const char id_class[] __asm__("s_0831b10c");

int sPhone_AppendEvCallWaiting(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct PhoneCallWaiting *c;
    const char *st;
    const char *cl;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        c = ev->cw;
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
        switch (c->callClass) {
        case 1:
            cl = cls_voice;
            break;
        case 2:
            cl = cls_data;
            break;
        case 4:
            cl = cls_fax;
            break;
        case 8:
            cl = cls_sms;
            break;
        case 16:
            cl = cls_dataCircuitSync;
            break;
        case 32:
            cl = cls_dataCircuitAsync;
            break;
        case 64:
            cl = cls_dedPacketAccess;
            break;
        case 128:
            cl = cls_dedPadAccess;
            break;
        default:
            cl = cls_voice;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_status, st) != 0)
            ret = 1;
        else if (GCFStruct_AppendIdentFV(gcf, id_class, cl) != 0)
            ret = 1;
    }
    return ret;
}
