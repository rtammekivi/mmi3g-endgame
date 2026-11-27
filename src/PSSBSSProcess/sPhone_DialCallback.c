/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCmd {
    int id;
    int type;
    char *number;
    char pad0c[0x48 - 0x0c];
    int flags;
    char prefix[8];
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    char padc58[0xf4c - 0xc58];
    int clirEnabled;
    int clirMode;
    char padf54[0xf98 - 0xf54];
    int dialPending;
    char padf9c[0xffc - 0xf9c];
    int dtmfActive;
    char *dtmfSeq;
    char pad1004[0x1018 - 0x1004];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const void *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(void *dst, const void *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strncat(char *dst, const void *src, unsigned int n) __asm__("FUN_0804840c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void sPhone_StripNumber(unsigned char *s) __asm__("FUN_08121c18");
int sPhone_CheckSSString(const void *s) __asm__("FUN_08121c80");
int sPhone_SendDialResp(struct sPhone *p, void *gcf, int callId, const char *reason, const char *result) __asm__("FUN_08121cf4");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_DialCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08121dc8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_dcInvalid[] __asm__("s_08318f7c");
extern const char msg_dcType[] __asm__("s_08318fa4");
extern const char msg_dcRespHeader[] __asm__("s_08318fd4");
extern const char id_number[] __asm__("s_08319010");
extern const char msg_dcNumber[] __asm__("s_08319018");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_dcNotOpen[] __asm__("s_08319074");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_dcPaused[] __asm__("s_083190b8");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_dcDtmf[] __asm__("s_083190fc");
extern const char msg_dcCalloc[] __asm__("s_0831913c");
extern const char msg_dcStrcpy[] __asm__("s_08319170");
extern const char msg_dcNoNumber[] __asm__("s_083191a4");
extern const char ss_clirSuppress[] __asm__("s_083191d0");
extern const char ss_clirInvoke[] __asm__("s_083191d8");
extern const char d_0830d8e2[] __asm__("d_0830d8e2");
extern const char msg_dcStrcat[] __asm__("s_083191e0");
extern const char msg_dcRespAdd[] __asm__("s_08319214");
extern const char msg_dcExecute[] __asm__("s_08319248");
extern const char reason_unknown[] __asm__("s_08319278");
extern const char msg_dcDialResp[] __asm__("s_08319290");

int sPhone_DialCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    char *number = 0;
    void *resp = 0;
    int respId = 0;
    unsigned int start = 1;
    int pause = 0;
    unsigned char *dial = 0;
    struct sPhone *p;
    unsigned int len;
    unsigned int i;
    unsigned char *s;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dcInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_dcType);
            err = 1;
        } else {
            cmd.type = 10;
            cmd.id = 0;
            cmd.number = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_number, &number) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcNumber);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcPaused);
                result = res_notAllowed;
            } else if (p->dtmfActive != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dcDtmf);
                result = res_notAllowed;
            } else {
                dial = internStarRec_PAL_calloc(StarRec_PAL_strlen(number) + 1, 1);
                if (dial == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_dcCalloc);
                    err = 1;
                } else if (StarRec_PAL_strcpy(dial, number) == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_dcStrcpy);
                    err = 1;
                } else {
                    if (StarRec_PAL_strlen(dial) != 0) {
                        sPhone_StripNumber(dial);
                        len = StarRec_PAL_strlen(dial);
                        if (len == 0) {
                            CDispatcher_SendError2Router(p->owner, msg_dcNoNumber);
                            result = res_paramError;
                        } else {
                            if (p->clirEnabled != 0 && sPhone_CheckSSString(dial) == 0) {
                                switch (p->clirMode) {
                                case 1:
                                    StarRec_PAL_strcpy(cmd.prefix, ss_clirSuppress);
                                    break;
                                case 2:
                                    StarRec_PAL_strcpy(cmd.prefix, ss_clirInvoke);
                                    break;
                                default:
                                    StarRec_PAL_strcpy(cmd.prefix, d_0830d8e2 + 2);
                                }
                            } else
                                StarRec_PAL_strcpy(cmd.prefix, d_0830d8e2 + 2);
                            if (sPhone_CheckSSString(dial) == 1) {
                                s = dial;
                                while (*s == ' ')
                                    s++;
                                s++;
                                if (*s == '*' || *s == '#')
                                    s++;
                                while (*s != '#' && *s != 0)
                                    s++;
                                start = s - dial + 2;
                            }
                            for (i = start; i < len && pause == 0; i++)
                                if (dial[i] == '+' || dial[i] == 'p' || dial[i] == 'w' || dial[i] == 'P'
                                    || dial[i] == 'W')
                                    pause = 1;
                            if (pause != 0) {
                                p->dtmfSeq = internStarRec_PAL_calloc(len - i + 1, 1);
                                if (p->dtmfSeq == 0) {
                                    CDispatcher_SendError2Router(p->owner, msg_dcCalloc);
                                    err = 1;
                                } else if (StarRec_PAL_strcpy(p->dtmfSeq, dial + i) == 0) {
                                    CDispatcher_SendError2Router(p->owner, msg_dcStrcpy);
                                    err = 1;
                                } else {
                                    p->dtmfActive = 1;
                                    len = i - 1;
                                }
                            }
                            cmd.number = internStarRec_PAL_calloc(len + 6, 1);
                            if (cmd.number == 0) {
                                CDispatcher_SendError2Router(p->owner, msg_dcCalloc);
                                err = 1;
                            } else if (StarRec_PAL_strcpy(cmd.number, cmd.prefix) == 0) {
                                CDispatcher_SendError2Router(p->owner, msg_dcStrcpy);
                                err = 1;
                            } else if (StarRec_PAL_strncat(cmd.number, dial, len) == 0) {
                                CDispatcher_SendError2Router(p->owner, msg_dcStrcat);
                                err = 1;
                            }
                        }
                    }
                    if (err == 0 && StarRec_PAL_strcmp(result, res_ok) == 0) {
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_dcRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_dcExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        } else
                            p->dialPending = 1;
                    }
                }
            }
            if (dial != 0)
                internStarRec_PAL_free(dial);
            if (err != 0) {
                if (cmd.number != 0)
                    internStarRec_PAL_free(cmd.number);
                if (p->dtmfSeq != 0) {
                    internStarRec_PAL_free(p->dtmfSeq);
                    p->dtmfSeq = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendDialResp(p, resp, 0, reason_unknown, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_dcDialResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
