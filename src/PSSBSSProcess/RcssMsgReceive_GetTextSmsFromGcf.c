/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    void *value;
};

struct RcssMsgIn {
    char pad[0x18];
    struct RcssNode *root;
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

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_GetTextSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssTextSms **out) __asm__("FUN_08109fd8");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsStatusEnum[] __asm__("d_08303e98");
extern const char id_tsStorage[] __asm__("s_082f7b0c");
extern const char id_tsIndex[] __asm__("s_082f8230");
extern const char id_tsStatus[] __asm__("s_082f8290");
extern const char id_tsText[] __asm__("s_082f8b6c");
extern const char msg_tsInvalid[] __asm__("s_082f8838");
extern const char msg_tsStorage[] __asm__("s_082f886c");
extern const char msg_tsIndexGet[] __asm__("s_082f88e0");
extern const char msg_tsStatusGet[] __asm__("s_082f8934");
extern const char msg_tsTextGet[] __asm__("s_082f8b78");
extern const char msg_tsIndexCount[] __asm__("s_082f8bcc");
extern const char msg_tsTextCount[] __asm__("s_082f8c20");
extern const char msg_tsTextSize[] __asm__("s_082f8c74");
extern const char msg_tsStateCount[] __asm__("s_082f8cc4");
extern const char msg_tsStateSize[] __asm__("s_082f8d18");
extern const char msg_tsAlloc[] __asm__("s_082f90a4");
extern const char id_tsSmsc[] __asm__("s_082f898c");
extern const char msg_tsSmscGet[] __asm__("s_082f899c");
extern const char msg_tsSmscCount[] __asm__("s_082f8d68");
extern const char msg_tsSmscSize[] __asm__("s_082f8dbc");
extern const char id_tsName[] __asm__("s_082f6c4c");
extern const char msg_tsNameGet[] __asm__("s_082f89f8");
extern const char msg_tsNameCount[] __asm__("s_082f8e0c");
extern const char msg_tsNameSize[] __asm__("s_082f8e60");
extern const char id_tsNumber[] __asm__("s_082f6b90");
extern const char msg_tsNumberGet[] __asm__("s_082f8a4c");
extern const char msg_tsNumberCount[] __asm__("s_082f8eb0");
extern const char msg_tsNumberSize[] __asm__("s_082f8f04");
extern const char id_tsTimestamp[] __asm__("s_082f8aa4");
extern const char msg_tsTimestampGet[] __asm__("s_082f8ab4");
extern const char msg_tsTimestampCount[] __asm__("s_082f8f54");
extern const char msg_tsTimestampSize[] __asm__("s_082f8fac");
extern const char id_tsZone[] __asm__("s_082f8b0c");
extern const char msg_tsZoneGet[] __asm__("s_082f8b18");
extern const char msg_tsZoneCount[] __asm__("s_082f9000");
extern const char msg_tsZoneSize[] __asm__("s_082f9054");

int RcssMsgReceive_GetTextSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssTextSms **out)
{
    struct RcssTextSms *list = 0;
    int storage = 0;
    struct RcssNode *indexL = 0;
    const char *storageId = 0;
    struct RcssNode *statusL = 0;
    struct RcssNode *smscL = 0;
    struct RcssNode *nameL = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *timestampL = 0;
    struct RcssNode *zoneL = 0;
    struct RcssNode *textL = 0;
    int nIndex = 0;
    int nText = 0;
    int n = 0;
    int ok = 1;
    int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_tsInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetIdentifier(msg, id_tsStorage, &storageId) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsStorage);
        } else
            storage = RcssEnum_ToValue(Rcss_smsStorageEnum, storageId);
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsIndex, &indexL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsIndexGet);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsStatus, &statusL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsStatusGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsSmsc, &smscL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsSmscGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsName, &nameL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsNameGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsNumber, &numberL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsNumberGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsTimestamp, &timestampL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsTimestampGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsZone, &zoneL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_tsZoneGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_tsText, &textL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsTextGet);
            ok = 0;
        }
    }
    if (ok != 0) {
        if (GCFStruct_CountListElements(indexL, &nIndex) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsIndexCount);
            ok = 0;
        }
        if (GCFStruct_CountListElements(textL, &nText) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsTextCount);
            ok = 0;
        } else if (nText > nIndex) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsTextSize);
            ok = 0;
        }
        if (statusL != 0) {
            if (GCFStruct_CountListElements(statusL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsStateCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsStateSize);
                ok = 0;
            }
        }
        if (smscL != 0) {
            if (GCFStruct_CountListElements(smscL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsSmscCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsSmscSize);
                ok = 0;
            }
        }
        if (nameL != 0) {
            if (GCFStruct_CountListElements(nameL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsNameCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsNameSize);
                ok = 0;
            }
        }
        if (numberL != 0) {
            if (GCFStruct_CountListElements(numberL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsNumberCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsNumberSize);
                ok = 0;
            }
        }
        if (timestampL != 0) {
            if (GCFStruct_CountListElements(timestampL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsTimestampCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsTimestampSize);
                ok = 0;
            }
        }
        if (zoneL != 0) {
            if (GCFStruct_CountListElements(zoneL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsZoneCount);
                ok = 0;
            } else if (nText != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_tsZoneSize);
                ok = 0;
            }
        }
    }
    if (ok != 0 && nIndex != 0) {
        list = internStarRec_PAL_calloc(nIndex, sizeof(struct RcssTextSms));
        if (list == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_tsAlloc);
            ok = 0;
        } else {
            StarRec_PAL_memset(list, 0, nIndex * sizeof(struct RcssTextSms));
            indexL = indexL->value;
            if (statusL != 0)
                statusL = statusL->value;
            if (smscL != 0)
                smscL = smscL->value;
            if (nameL != 0)
                nameL = nameL->value;
            if (numberL != 0)
                numberL = numberL->value;
            if (timestampL != 0)
                timestampL = timestampL->value;
            if (zoneL != 0)
                zoneL = zoneL->value;
            if (textL != 0)
                textL = textL->value;
            for (i = 0; indexL != 0; i++) {
                list[i].storage = storage;
                list[i].index = (int)indexL->value;
                indexL = indexL->next;
                if (statusL != 0) {
                    list[i].status = RcssEnum_ToValue(Rcss_smsStatusEnum, statusL->value);
                    statusL = statusL->next;
                }
                if (smscL != 0) {
                    StarRec_PAL_strncpy(list[i].smsc, smscL->value, 19);
                    smscL = smscL->next;
                }
                if (nameL != 0) {
                    StarRec_PAL_strncpy(list[i].name, nameL->value, 40);
                    nameL = nameL->next;
                }
                if (numberL != 0) {
                    StarRec_PAL_strncpy(list[i].number, numberL->value, 40);
                    numberL = numberL->next;
                }
                if (timestampL != 0) {
                    StarRec_PAL_strncpy(list[i].timestamp, timestampL->value, 49);
                    timestampL = timestampL->next;
                }
                if (zoneL != 0) {
                    list[i].zone = (int)zoneL->value;
                    zoneL = zoneL->next;
                }
                if (textL != 0) {
                    list[i].text = textL->value;
                    textL = textL->next;
                }
            }
        }
    }
    if (ok == 0) {
        if (list != 0)
            internStarRec_PAL_free(list);
        *out = 0;
        return 0;
    }
    *out = list;
    return nIndex;
}
