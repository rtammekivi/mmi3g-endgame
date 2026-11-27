/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsLocation {
    unsigned int index : 11;
    unsigned int storage : 5;
};

struct PhoneEvent {
    char pad00[0x14];
    struct SmsLocation loc;
};

int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int sPhone_AppendEvSmsReceived(void *gcf, struct PhoneEvent *ev) __asm__("FUN_08137430");

extern const char sms_sm[] __asm__("s_0831f364");
extern const char sms_me[] __asm__("s_0831f37c");
extern const char sms_mt[] __asm__("s_0831f394");
extern const char sms_bm[] __asm__("s_0831f3ac");
extern const char sms_ta[] __asm__("s_0831f3c4");
extern const char sms_sr[] __asm__("s_0831f3dc");
extern const char id_index[] __asm__("s_08319370");
extern const char id_storage[] __asm__("s_0831f280");

int sPhone_AppendEvSmsReceived(void *gcf, struct PhoneEvent *ev)
{
    int ret = 0;
    const char *v;
    int idx;

    if (gcf == 0)
        ret = 2;
    else if (ev == 0)
        ret = 2;
    else {
        idx = ev->loc.index;
        switch (ev->loc.storage) {
        case 0:
            v = sms_sm;
            break;
        case 1:
            v = sms_me;
            break;
        case 2:
            v = sms_mt;
            break;
        case 3:
            v = sms_bm;
            break;
        case 4:
            v = sms_ta;
            break;
        case 5:
            v = sms_sr;
            break;
        default:
            v = sms_sm;
        }
        if (GCFStruct_AppendIntFV(gcf, id_index, idx) != 0
            || GCFStruct_AppendIdentFV(gcf, id_storage, v) != 0)
            ret = 1;
    }
    return ret;
}
