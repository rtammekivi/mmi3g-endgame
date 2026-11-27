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

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_GetPduSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssSms **out) __asm__("FUN_08109b58");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const struct RcssEnum Rcss_smsStatusEnum[] __asm__("d_08303e98");
extern const char id_psStorage[] __asm__("s_082f7b0c");
extern const char id_psIndex[] __asm__("s_082f8230");
extern const char id_psStatus[] __asm__("s_082f8290");
extern const char id_psName[] __asm__("s_082f6c4c");
extern const char id_psPdu[] __asm__("s_082f8344");
extern const char id_psSmsId[] __asm__("s_082f83a4");
extern const char id_psPart[] __asm__("s_082f83b0");
extern const char id_psTotal[] __asm__("s_082f83c4");
extern const char msg_psInvalid[] __asm__("s_082f8188");
extern const char msg_psStorage[] __asm__("s_082f81bc");
extern const char msg_psIndexGet[] __asm__("s_082f823c");
extern const char msg_psStatusGet[] __asm__("s_082f829c");
extern const char msg_psNameGet[] __asm__("s_082f82f0");
extern const char msg_psPduGet[] __asm__("s_082f8350");
extern const char msg_psIndexCount[] __asm__("s_082f83d8");
extern const char msg_psPduCount[] __asm__("s_082f842c");
extern const char msg_psPduSize[] __asm__("s_082f847c");
extern const char msg_psStateCount[] __asm__("s_082f84c8");
extern const char msg_psStateSize[] __asm__("s_082f851c");
extern const char msg_psNameCount[] __asm__("s_082f856c");
extern const char msg_psNameSize[] __asm__("s_082f85bc");
extern const char msg_psSmsIdCount[] __asm__("s_082f860c");
extern const char msg_psSmsIdSize[] __asm__("s_082f8660");
extern const char msg_psPartCount[] __asm__("s_082f86b0");
extern const char msg_psPartSize[] __asm__("s_082f8704");
extern const char msg_psTotalCount[] __asm__("s_082f8754");
extern const char msg_psTotalSize[] __asm__("s_082f87a8");
extern const char msg_psAlloc[] __asm__("s_082f87fc");

int RcssMsgReceive_GetPduSmsFromGcf(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssSms **out)
{
    struct RcssSms *list = 0;
    int storage = 0;
    const char *storageId = 0;
    struct RcssNode *indexL = 0;
    struct RcssNode *statusL = 0;
    struct RcssNode *nameL = 0;
    struct RcssNode *pduL = 0;
    struct RcssNode *smsIdL = 0;
    struct RcssNode *partL = 0;
    struct RcssNode *totalL = 0;
    int nIndex = 0;
    int nPdu = 0;
    int n = 0;
    int ok = 1;
    int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_psInvalid);
        ok = 0;
    }
    if (ok != 0) {
        if (GCFStruct_GetIdentifier(msg, id_psStorage, &storageId) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_psStorage);
        } else
            storage = RcssEnum_ToValue(Rcss_smsStorageEnum, storageId);
        if (GCFStruct_GetNextFV4Name(msg->root, id_psIndex, &indexL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psIndexGet);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_psStatus, &statusL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_psStatusGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_psName, &nameL) != 0) {
            if (s != 0)
                CDispatcher_SendInfo2Router(s->owner, msg_psNameGet);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_psPdu, &pduL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psPduGet);
            ok = 0;
        }
        GCFStruct_GetNextFV4Name(msg->root, id_psSmsId, &smsIdL);
        GCFStruct_GetNextFV4Name(msg->root, id_psPart, &partL);
        GCFStruct_GetNextFV4Name(msg->root, id_psTotal, &totalL);
    }
    if (ok != 0) {
        if (GCFStruct_CountListElements(indexL, &nIndex) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psIndexCount);
            ok = 0;
        }
        if (GCFStruct_CountListElements(pduL, &nPdu) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psPduCount);
            ok = 0;
        } else if (nPdu > nIndex) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psPduSize);
            ok = 0;
        }
        if (statusL != 0) {
            if (GCFStruct_CountListElements(statusL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psStateCount);
                ok = 0;
            } else if (nPdu != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psStateSize);
                ok = 0;
            }
        }
        if (nameL != 0) {
            if (GCFStruct_CountListElements(nameL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psNameCount);
                ok = 0;
            } else if (nPdu != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psNameSize);
                ok = 0;
            }
        }
        if (smsIdL != 0) {
            if (GCFStruct_CountListElements(smsIdL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psSmsIdCount);
                ok = 0;
            } else if (nPdu != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psSmsIdSize);
                ok = 0;
            }
        }
        if (partL != 0) {
            if (GCFStruct_CountListElements(partL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psPartCount);
                ok = 0;
            } else if (nPdu != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psPartSize);
                ok = 0;
            }
        }
        if (totalL != 0) {
            if (GCFStruct_CountListElements(totalL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psTotalCount);
                ok = 0;
            } else if (nPdu != n) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_psTotalSize);
                ok = 0;
            }
        }
    }
    if (ok != 0 && nIndex != 0) {
        list = internStarRec_PAL_calloc(nIndex, sizeof(struct RcssSms));
        if (list == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_psAlloc);
            ok = 0;
        } else {
            StarRec_PAL_memset(list, 0, nIndex * sizeof(struct RcssSms));
            indexL = indexL->value;
            if (statusL != 0)
                statusL = statusL->value;
            if (nameL != 0)
                nameL = nameL->value;
            if (pduL != 0)
                pduL = pduL->value;
            if (smsIdL != 0)
                smsIdL = smsIdL->value;
            if (partL != 0)
                partL = partL->value;
            if (totalL != 0)
                totalL = totalL->value;
            for (i = 0; indexL != 0; i++) {
                list[i].storage = storage;
                list[i].index = (int)indexL->value;
                indexL = indexL->next;
                if (statusL != 0) {
                    list[i].status = RcssEnum_ToValue(Rcss_smsStatusEnum, statusL->value);
                    statusL = statusL->next;
                }
                if (nameL != 0) {
                    StarRec_PAL_strncpy(list[i].name, nameL->value, 40);
                    nameL = nameL->next;
                }
                if (pduL != 0) {
                    StarRec_PAL_strncpy(list[i].pdu, pduL->value, 362);
                    pduL = pduL->next;
                }
                if (smsIdL != 0 && partL != 0 && totalL != 0) {
                    list[i].smsId = (int)smsIdL->value;
                    list[i].part = (int)partL->value;
                    list[i].total = (int)totalL->value;
                    smsIdL = smsIdL->next;
                    partL = partL->next;
                    totalL = totalL->next;
                } else {
                    list[i].smsId = 0;
                    list[i].part = 1;
                    list[i].total = 1;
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
