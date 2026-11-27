/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaRm {
    void *owner;
    char pad4[0x270 - 4];
    int systemStatus;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *req, const char *key, char **value) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int MediaRm_ResMgr_StatusChange(struct MediaRm *m, int status) __asm__("FUN_081ffd38");

extern const char msg_noEvnt[] __asm__("s_0838f678");
extern const char str_systemStatus[] __asm__("s_0838f6c8");
extern const char msg_systemStatus[] __asm__("s_0838f6d8");
extern const char str_powerOn[] __asm__("s_0838f73c");
extern const char str_powerOff[] __asm__("s_0838f754");
extern const char str_unplugged[] __asm__("s_0838f76c");
extern const char msg_illegal[] __asm__("s_0838f78c");
extern const char msg_statusFailed[] __asm__("s_0838f7c4");

int sMediaRm_EvntAvrcpSystemStatusChanged(void *p, void *ev) __asm__("FUN_082006c4");

int sMediaRm_EvntAvrcpSystemStatusChanged(void *p, void *ev)
{
    struct MediaRm *m = p;
    int ret = 0;
    char *status;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetIdentifier(ev, str_systemStatus, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_systemStatus);
    } else {
        if (StarRec_PAL_strcmp(str_powerOn, status) == 0)
            m->systemStatus = 1;
        else if (StarRec_PAL_strcmp(str_powerOff, status) == 0)
            m->systemStatus = 2;
        else if (StarRec_PAL_strcmp(str_unplugged, status) == 0)
            m->systemStatus = 3;
        else {
            m->systemStatus = 0;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_illegal);
        }
        if (MediaRm_ResMgr_StatusChange(m, 128) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusFailed);
        }
    }
    return ret;
}
