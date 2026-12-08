/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-cse-follow-jumps */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    void *value;
};

struct RcssMsgIn {
    int type;
    char pad[0x14];
    struct RcssNode *root;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int GRemoteCtrl_KeypadApply(struct GRemoteCtrl *grc) __asm__("FUN_08114a40");
int RcssMsgReceive_CallList(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_08108b54");

extern const struct RcssEnum Rcss_callStateEnum[] __asm__("d_08304220");
extern const struct RcssEnum Rcss_callTypeEnum[] __asm__("d_083041c8");
extern const struct RcssEnum Rcss_releaseCauseEnum[] __asm__("d_083041e8");
extern const char msg_clInvalid[] __asm__("s_082f6a48");
extern const char id_clCallId[] __asm__("s_082f6a74");
extern const char msg_clCallIdGet[] __asm__("s_082f6a84");
extern const char id_clState[] __asm__("s_082f6ad0");
extern const char msg_clStateGet[] __asm__("s_082f6ae0");
extern const char id_clType[] __asm__("s_082f6b30");
extern const char msg_clTypeGet[] __asm__("s_082f6b40");
extern const char id_clNumber[] __asm__("s_082f6b90");
extern const char msg_clNumberGet[] __asm__("s_082f6b9c");
extern const char id_clNumberType[] __asm__("s_082f6be8");
extern const char msg_clNumberTypeGet[] __asm__("s_082f6bfc");
extern const char id_clName[] __asm__("s_082f6c4c");
extern const char msg_clNameGet[] __asm__("s_082f6c58");
extern const char id_clConference[] __asm__("s_082f6ca0");
extern const char msg_clConferenceGet[] __asm__("s_082f6cb0");
extern const char id_clReleaseCause[] __asm__("s_082f6d00");
extern const char id_clDuration[] __asm__("s_082f6d14");
extern const char msg_clDurationGet[] __asm__("s_082f6d24");
extern const char msg_clCallIdCount[] __asm__("s_082f6d70");
extern const char msg_clStateCount[] __asm__("s_082f6dc0");
extern const char msg_clStateSize[] __asm__("s_082f6e14");
extern const char msg_clTypeCount[] __asm__("s_082f6e60");
extern const char msg_clTypeSize[] __asm__("s_082f6eb0");
extern const char msg_clNumberCount[] __asm__("s_082f6efc");
extern const char msg_clNumberSize[] __asm__("s_082f6f4c");
extern const char msg_clNumberTypeCount[] __asm__("s_082f6f94");
extern const char msg_clNumberTypeSize[] __asm__("s_082f6fe8");
extern const char msg_clNameCount[] __asm__("s_082f7034");
extern const char msg_clNameSize[] __asm__("s_082f7080");
extern const char msg_clConferenceCount[] __asm__("s_082f70c8");
extern const char msg_clConferenceSize[] __asm__("s_082f711c");
extern const char msg_clReleaseCauseCount[] __asm__("s_082f7168");
extern const char msg_clReleaseCauseSize[] __asm__("s_082f71bc");
extern const char msg_clDurationCount[] __asm__("s_082f720c");
extern const char msg_clDurationSize[] __asm__("s_082f725c");
extern const char msg_clCallIdRange[] __asm__("s_082f72a8");
extern const char msg_clRing[] __asm__("s_082f72d8");
extern const char msg_clCallList[] __asm__("s_082f7324");
extern const char msg_clKeys[] __asm__("s_082f7370");

int RcssMsgReceive_CallList(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    int ok = 1;
    struct RcssNode *idL = 0;
    struct RcssNode *stateL = 0;
    struct RcssNode *typeL = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *numTypeL = 0;
    struct RcssNode *nameL = 0;
    struct RcssNode *confL = 0;
    struct RcssNode *causeL = 0;
    struct RcssNode *durL = 0;
    int n = 0;
    int m = 0;
    unsigned int old;
    int i;
    unsigned int k;

    if (s == 0) {
        ok = 0;
    } else {
        old = s->grc->data.fd44;
        {
            register unsigned int z __asm__("r2") = 0;
            s->grc->data.fd40 = z;
        }
        if (msg == 0) {
            CDispatcher_SendError2Router(s->owner, msg_clInvalid);
            ok = 0;
        } else {
        if (GCFStruct_GetNextFV4Name(msg->root, id_clCallId, &idL) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_clCallIdGet);
            ok = 0;
        } else if (GCFStruct_GetNextFV4Name(msg->root, id_clState, &stateL) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_clStateGet);
            ok = 0;
        } else {
            if (GCFStruct_GetNextFV4Name(msg->root, id_clType, &typeL) != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_clTypeGet);
            if (GCFStruct_GetNextFV4Name(msg->root, id_clNumber, &numberL) != 0) {
                void *owner = s->owner;
                register int z __asm__("r6");
                __asm__ volatile ("" : : "r" (z));
                CDispatcher_SendError2Router(owner, msg_clNumberGet);
                ok = 0;
            } else {
                if (GCFStruct_GetNextFV4Name(msg->root, id_clNumberType, &numTypeL) != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_clNumberTypeGet);
                if (GCFStruct_GetNextFV4Name(msg->root, id_clName, &nameL) != 0 && s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_clNameGet);
                if (GCFStruct_GetNextFV4Name(msg->root, id_clConference, &confL) != 0 && s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_clConferenceGet);
                GCFStruct_GetNextFV4Name(msg->root, id_clReleaseCause, &causeL);
                if (GCFStruct_GetNextFV4Name(msg->root, id_clDuration, &durL) != 0 && s != 0)
                    CDispatcher_SendInfo2Router(s->owner, msg_clDurationGet);
                if (idL != 0 && GCFStruct_CountListElements(idL, &n) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_clCallIdCount);
                    ok = 0;
                    goto end;
                }
                if (stateL != 0) {
                    if (GCFStruct_CountListElements(stateL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clStateCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clStateSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (typeL != 0) {
                    if (GCFStruct_CountListElements(typeL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clTypeCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clTypeSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (numberL != 0) {
                    if (GCFStruct_CountListElements(numberL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clNumberCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clNumberSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (numTypeL != 0) {
                    if (GCFStruct_CountListElements(numTypeL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendInfo2Router(s->owner, msg_clNumberTypeCount);
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clNumberTypeSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (nameL != 0) {
                    if (GCFStruct_CountListElements(nameL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendInfo2Router(s->owner, msg_clNameCount);
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clNameSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (confL != 0) {
                    if (GCFStruct_CountListElements(confL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clConferenceCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clConferenceSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (causeL != 0) {
                    if (GCFStruct_CountListElements(causeL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clReleaseCauseCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clReleaseCauseSize);
                        ok = 0;
                        goto end;
                    }
                }
                if (durL != 0) {
                    if (GCFStruct_CountListElements(durL, &m) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clDurationCount);
                        ok = 0;
                        goto end;
                    } else if (n != m) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_clDurationSize);
                        ok = 0;
                        goto end;
                    }
                }
                {
                    StarRec_PAL_memset(s->grc->data.call, 0, sizeof s->grc->data.call);
                    s->grc->data.fd44 = 0;
                    if (n != 0) {
                        idL = idL->value;
                        stateL = stateL->value;
                        if (typeL != 0)
                            typeL = typeL->value;
                        if (numberL != 0)
                            numberL = numberL->value;
                        if (numTypeL != 0)
                            numTypeL = numTypeL->value;
                        if (nameL != 0)
                            nameL = nameL->value;
                        if (confL != 0)
                            confL = confL->value;
                        if (causeL != 0)
                            causeL = causeL->value;
                        if (durL != 0)
                            durL = durL->value;
                        while (idL != 0) {
                            i = (int)idL->value - 1;
                            if ((unsigned int)i > 6) {
                                if (s != 0)
                                    CDispatcher_SendError2Router(s->owner, msg_clCallIdRange);
                                ok = 0;
                                break;
                            }
                            s->grc->data.call[i].state = RcssEnum_ToValue(Rcss_callStateEnum, stateL->value);
                            s->grc->data.fd44 |= 1 << s->grc->data.call[i].state;
                            if (typeL != 0)
                                s->grc->data.call[i].callType = RcssEnum_ToValue(Rcss_callTypeEnum, typeL->value);
                            if (numberL != 0)
                                StarRec_PAL_strncpy(s->grc->data.call[i].number, numberL->value, 0xa0);
                            if (numTypeL != 0)
                                s->grc->data.call[i].type = (int)numTypeL->value;
                            if (nameL != 0)
                                StarRec_PAL_strncpy(s->grc->data.call[i].name, nameL->value, 0xa0);
                            if (confL != 0)
                                s->grc->data.call[i].mpty = (int)confL->value;
                            if (causeL != 0)
                                s->grc->data.call[i].cause = RcssEnum_ToValue(Rcss_releaseCauseEnum, causeL->value);
                            if (durL != 0)
                                s->grc->data.call[i].prio = (int)durL->value;
                            s->grc->data.call[i].used = 1;
                            idL = idL->next;
                            stateL = stateL->next;
                            if (typeL != 0)
                                typeL = typeL->next;
                            if (numberL != 0)
                                numberL = numberL->next;
                            if (numTypeL != 0)
                                numTypeL = numTypeL->next;
                            if (nameL != 0)
                                nameL = nameL->next;
                            if (confL != 0)
                                confL = confL->next;
                            if (causeL != 0)
                                causeL = causeL->next;
                            if (durL != 0)
                                durL = durL->next;
                        }
                    }
                }
            }
        }
end:
    if (ok != 0) {
        if ((s->grc->data.fd44 & 0x10) != 0 && (s->grc->data.fd44 & 0x2f) != 0) {
            for (k = 0; k < 7; k++) {
                if (s->grc->data.call[k].used != 0 && s->grc->data.call[k].state == 4)
                    s->grc->data.call[k].state = 5;
            }
            s->grc->data.fd44 = (s->grc->data.fd44 & ~0x10) | 0x20;
        }
        s->grc->data.fd40 = 1;
        if ((s->grc->data.fd44 & 0x10) != 0 && (old & 0x10) == 0
            && GRemote_onSendResp(s->grc, 0x9b, 0, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_clRing);
            ok = 0;
        }
        if (GRemote_onSendResp(s->grc, 101, 0, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_clCallList);
            ok = 0;
        }
        if (GRemoteCtrl_KeypadApply(s->grc) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_clKeys);
            ok = 0;
        }
    }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
