/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PhoneFacilityLock {
    unsigned int status;
    unsigned int type;
    unsigned int callClass;
};

struct PhoneEvent {
    char pad00[0x14];
    struct PhoneFacilityLock *fl;
};

int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sPhone_AppendEvFacilityLock(void *gcf, struct PhoneEvent *ev) __asm__("FUN_081385a0");

extern const char fl_unknown[] __asm__("s_0832e374");
extern const char fl_outgoing[] __asm__("s_0831b238");
extern const char fl_outgoingInt[] __asm__("s_0831b254");
extern const char fl_outgoingIntEx[] __asm__("s_0831b274");
extern const char fl_incoming[] __asm__("s_0831b294");
extern const char fl_incomingRoam[] __asm__("s_0831b2b0");
extern const char fl_all[] __asm__("s_0831b2d0");
extern const char fl_allOutgoing[] __asm__("s_0831b2e4");
extern const char fl_allIncoming[] __asm__("s_0831b304");
extern const char fl_pinEntry[] __asm__("s_0831b324");
extern const char sss_inactive[] __asm__("s_0832e2f0");
extern const char sss_active[] __asm__("s_0832e308");
extern const char sss_tempRestricted[] __asm__("s_0832e320");
extern const char sss_tempAllowed[] __asm__("s_0832e340");
extern const char sss_unknown[] __asm__("s_0832e35c");
extern const char cls_none[] __asm__("s_0832e38c");
extern const char cls_voice[] __asm__("s_0831b3bc");
extern const char cls_data[] __asm__("s_0831b3d4");
extern const char cls_fax[] __asm__("s_0831b3ec");
extern const char cls_sms[] __asm__("s_0831b400");
extern const char cls_dataCircuitSync[] __asm__("s_0831b414");
extern const char cls_dataCircuitAsync[] __asm__("s_0831b438");
extern const char cls_dedPacketAccess[] __asm__("s_0831b45c");
extern const char cls_dedPadAccess[] __asm__("s_0831b480");
extern const char id_type[] __asm__("s_0831b018");
extern const char id_lockState[] __asm__("s_0831b624");
extern const char id_class[] __asm__("s_0831b10c");

int sPhone_AppendEvFacilityLock(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    struct PhoneFacilityLock *f;
    const char *t;
    const char *v;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        f = ev->fl;
        switch (f->type) {
        case 0:
            t = fl_outgoing;
            break;
        case 1:
            t = fl_outgoingInt;
            break;
        case 2:
            t = fl_outgoingIntEx;
            break;
        case 3:
            t = fl_incoming;
            break;
        case 4:
            t = fl_incomingRoam;
            break;
        case 5:
            t = fl_all;
            break;
        case 6:
            t = fl_allOutgoing;
            break;
        case 7:
            t = fl_allIncoming;
            break;
        case 8:
            t = fl_pinEntry;
            break;
        default:
            t = fl_unknown;
        }
        if (GCFStruct_AppendIdentFV(gcf, id_type, t) != 0)
            ret = 1;
        else {
            switch (f->status) {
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
            if (GCFStruct_AppendIdentFV(gcf, id_lockState, v) != 0)
                ret = 1;
            else {
                if (StarRec_PAL_strcmp(fl_pinEntry, t) != 0 && StarRec_PAL_strcmp(fl_unknown, t) != 0) {
                    switch (f->callClass) {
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
                } else
                    v = cls_none;
                if (GCFStruct_AppendIdentFV(gcf, id_class, v) != 0)
                    ret = 1;
            }
        }
    }
    return ret;
}
