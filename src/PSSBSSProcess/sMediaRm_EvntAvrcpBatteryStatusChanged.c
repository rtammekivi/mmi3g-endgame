/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x274 - 4];
    int batteryStatus;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");

extern const char msg_noEvnt[] __asm__("s_0838f488");
extern const char str_batteryStatus[] __asm__("s_0838f4d8");
extern const char msg_batteryStatus[] __asm__("s_0838f4e8");
extern const char str_normal[] __asm__("s_0838f54c");
extern const char str_warning[] __asm__("s_0838f56c");
extern const char str_critical[] __asm__("s_0838f58c");
extern const char str_external[] __asm__("s_0838f5ac");
extern const char str_fullCharge[] __asm__("s_0838f5cc");
extern const char msg_illegal[] __asm__("s_0838f5f0");
extern const char msg_statusFailed[] __asm__("s_0838f628");

int sMediaRm_EvntAvrcpBatteryStatusChanged(void *p, void *ev) __asm__("FUN_082005c8");

int sMediaRm_EvntAvrcpBatteryStatusChanged(void *p, void *ev)
{
    struct MediaRm *m = p;
    int ret = 0;
    char *status;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_batteryStatus, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_batteryStatus);
    } else {
        if (StarRec_PAL_strcmp(str_normal, status) == 0)
            m->batteryStatus = 1;
        else if (StarRec_PAL_strcmp(str_warning, status) == 0)
            m->batteryStatus = 2;
        else if (StarRec_PAL_strcmp(str_critical, status) == 0)
            m->batteryStatus = 3;
        else if (StarRec_PAL_strcmp(str_external, status) == 0)
            m->batteryStatus = 4;
        else if (StarRec_PAL_strcmp(str_fullCharge, status) == 0)
            m->batteryStatus = 5;
        else {
            m->batteryStatus = 0;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_illegal);
        }
        if (MediaRm_ResMgr_StatusChange(m, 64) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusFailed);
        }
    }
    return ret;
}
