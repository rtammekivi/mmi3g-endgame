/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
    char pad04[0x14 - 0x04];
    const char *name;
};

struct sPhoneHfCmd {
    int id;
    int type;
    int on;
    char pad0c[0x48 - 0x0c];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int sPhone_SetAudioMode(struct sPhone *p, const char *mode) __asm__("FUN_081291c4");
int GPhone_Execute(void *phone, struct sPhoneHfCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_ProcessNADPower(void *handle, void *msg) __asm__("FUN_0813c9e4");
int sPhone_ProcessNADModemState(void *handle, unsigned int state) __asm__("FUN_0812b254");
int sPhone_EventCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813cc8c");

extern const char msg_evInvalid[] __asm__("s_08332b80");
extern const char msg_evType[] __asm__("s_08332bac");
extern const char ev_handsfree[] __asm__("s_08332bdc");
extern const char id_mode[] __asm__("s_0831c054");
extern const char msg_evGetMode[] __asm__("s_08332bf0");
extern const char hf_on[] __asm__("s_08321798");
extern const char audio_on[] __asm__("s_08321788");
extern const char audio_off[] __asm__("s_083179b0");
extern const char msg_evExecute[] __asm__("s_08332c30");
extern const char ev_phonePower[] __asm__("s_08317908");
extern const char msg_evNadPower[] __asm__("s_08332c64");
extern const char ev_modemStatus[] __asm__("s_08317924");
extern const char id_status[] __asm__("s_08320578");
extern const char msg_evGetStatus[] __asm__("s_08332ca0");
extern const char msg_evModemState[] __asm__("s_08332cdc");
extern const char msg_evUnknown[] __asm__("s_08332d1c");

int sPhone_EventCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneHfCmd cmd;
    const char *mode = 0;
    int *status = 0;
    struct sPhone *p = 0;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_evInvalid);
            err = 1;
        } else if (msg->type != 4) {
            CDispatcher_SendError2Router(p->owner, msg_evType);
            err = 1;
        } else if (StarRec_PAL_strcmp(msg->name, ev_handsfree) == 0) {
            if (GCFStruct_GetIdentifier(msg, id_mode, &mode) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_evGetMode);
                err = 1;
            } else {
                if (StarRec_PAL_strcmp(mode, hf_on) == 0) {
                    sPhone_SetAudioMode(p, audio_on);
                    cmd.on = 1;
                } else {
                    sPhone_SetAudioMode(p, audio_off);
                    cmd.on = 0;
                }
                cmd.type = 35;
                cmd.id = 0;
                cmd.flags = 1;
                if (GPhone_Execute(p->phone, &cmd, 0) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_evExecute);
                    err = 1;
                }
            }
        } else if (StarRec_PAL_strcmp(msg->name, ev_phonePower) == 0) {
            if (sPhone_ProcessNADPower(p, msg) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_evNadPower);
                err = 1;
            }
        } else if (StarRec_PAL_strcmp(msg->name, ev_modemStatus) == 0) {
            if (GCFStruct_GetInteger(msg, id_status, &status) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_evGetStatus);
                err = 1;
            } else if (sPhone_ProcessNADModemState(p, *status) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_evModemState);
                err = 1;
            }
        } else {
            CDispatcher_SendError2Router(p->owner, msg_evUnknown);
            err = 1;
        }
    }
    return err;
}
