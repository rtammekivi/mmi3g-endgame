/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssNode;
struct RcssSms;
struct RcssTextSms;

struct RcssMsgIn {
    int type;
    char pad[0x14];
    struct RcssNode *root;
};

struct RcssSms {
    int storage;
    int index;
    int status;
    char name[41];
    char pdu[363];
    int smsId;
    int part;
    int total;
};

struct RcssTextSms {
    int storage;
    int index;
    int status;
    char smsc[20];
    char name[41];
    char number[41];
    char timestamp[54];
    int zone;
    int f172;
    void *text;
};

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int RcssMsgReceive_GetPduSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssSms **out) __asm__("FUN_08109b58");
int RcssMsgReceive_GetTextSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssTextSms **out) __asm__("FUN_08109fd8");
int RcssMsgReceive_SmsGetDetails(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810a518");

extern const char id_sdPdu[] __asm__("s_082f8344");
extern const char msg_sdInvalid[] __asm__("s_082f90e0");
extern const char msg_sdNotify[] __asm__("s_082f9110");
extern const char msg_sdPushPdu[] __asm__("s_082f9164");
extern const char msg_sdPushConcat[] __asm__("s_082f91b8");
extern const char msg_sdGetNewPdu[] __asm__("s_082f921c");
extern const char msg_sdNoSms[] __asm__("s_082f9270");
extern const char msg_sdPushText[] __asm__("s_082f92a0");
extern const char msg_sdGetNewText[] __asm__("s_082f92f4");

int RcssMsgReceive_SmsGetDetails(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    struct RcssNode *pdu = 0;
    int ok = 1;
    unsigned int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_sdInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetNextFV4Name(msg->root, id_sdPdu, &pdu) == 0) {
            struct RcssSms *list = 0;
            int n = RcssMsgReceive_GetPduSmsFromGcf(s, msg, &list);

            if (n == 0 || list == 0) {
                if (msg->type != 4) {
                    if (s != 0)
                        CDispatcher_SendInfo2Router(s->owner, msg_sdNoSms);
                } else if (GRemote_onSendResp(s->grc, 0xa7, 0, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_sdNotify);
                    ok = 0;
                }
            } else {
                if (msg->type == 4) {
                    i = 0;
                    if (GRemote_onSendResp(s->grc, 0xa7, &n, 0) == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_sdNotify);
                        ok = 0;
                    } else {
                        for (; i < n; i++) {
                            if (list[i].smsId == 0 && list[i].part == 1 && list[i].total == 1) {
                                if (GRemote_onSendResp(s->grc, 0xae, &list[i], i) == 0) {
                                    if (s != 0)
                                        CDispatcher_SendInfo2Router(s->owner, msg_sdPushPdu);
                                    break;
                                }
                            } else if (GRemote_onSendResp(s->grc, 0xaf, &list[i], i) == 0) {
                                if (s != 0)
                                    CDispatcher_SendInfo2Router(s->owner, msg_sdPushConcat);
                                break;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        if (GRemote_onSendResp(s->grc, 0xab, &list[i], 0) == 0) {
                            if (s != 0)
                                CDispatcher_SendError2Router(s->owner, msg_sdGetNewPdu);
                            ok = 0;
                            break;
                        }
                    }
                }
                internStarRec_PAL_free(list);
            }
        } else {
            struct RcssTextSms *list = 0;
            int n = RcssMsgReceive_GetTextSmsFromGcf(s, msg, &list);

            if (n == 0 || list == 0) {
                if (msg->type != 4) {
                    if (s != 0)
                        CDispatcher_SendInfo2Router(s->owner, msg_sdNoSms);
                } else if (GRemote_onSendResp(s->grc, 0xa7, 0, 0) == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_sdNotify);
                    ok = 0;
                }
            } else {
                if (msg->type == 4) {
                    i = 0;
                    if (GRemote_onSendResp(s->grc, 0xa7, &n, 0) == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_sdNotify);
                        ok = 0;
                    } else {
                        for (; i < n; i++) {
                            if (GRemote_onSendResp(s->grc, 0xaa, &list[i], i) == 0) {
                                if (s != 0)
                                    CDispatcher_SendInfo2Router(s->owner, msg_sdPushText);
                                break;
                            }
                        }
                    }
                } else {
                    for (i = 0; i < n; i++) {
                        if (GRemote_onSendResp(s->grc, 0xa8, &list[i], 0) == 0) {
                            if (s != 0)
                                CDispatcher_SendError2Router(s->owner, msg_sdGetNewText);
                            ok = 0;
                            break;
                        }
                    }
                }
                internStarRec_PAL_free(list);
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
