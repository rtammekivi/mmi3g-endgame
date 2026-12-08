/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssNode {
    struct RcssNode *next;
    int pad[4];
    int value;
};

struct RcssMsgIn {
    int type;
    char pad[0x14];
    struct RcssNode *root;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_SmsReadStorages(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_081098f8");

extern const struct RcssEnum Rcss_smsStorageEnum[] __asm__("d_08303ee8");
extern const char msg_rsInvalid[] __asm__("s_082f7de0");
extern const char id_storageList[] __asm__("s_082f7e14");
extern const char msg_rsStorageList[] __asm__("s_082f7e24");
extern const char id_usedList[] __asm__("s_082f7e80");
extern const char msg_rsUsedList[] __asm__("s_082f7e8c");
extern const char id_totalList[] __asm__("s_082f7ee0");
extern const char msg_rsTotalList[] __asm__("s_082f7eec");
extern const char msg_rsCountStorage[] __asm__("s_082f7f40");
extern const char msg_rsCountUsed[] __asm__("s_082f7f98");
extern const char msg_rsCountTotal[] __asm__("s_082f7fe8");
extern const char msg_rsCountDiffer[] __asm__("s_082f8038");
extern const char msg_rsStorageCount[] __asm__("s_082f8088");
extern const char msg_rsUsedCount[] __asm__("s_082f80dc");
extern const char msg_rsResp[] __asm__("s_082f8130");

int RcssMsgReceive_SmsReadStorages(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    int storage = 0;
    int flag = 0;
    struct RcssNode *storageL = 0;
    struct RcssNode *usedL = 0;
    struct RcssNode *totalL = 0;
    int nStorage = 0;
    int nUsed = 0;
    int nTotal = 0;
    int ok = 1;
    unsigned int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_rsInvalid);
        ok = 0;
    } else {
        if (GCFStruct_GetNextFV4Name(msg->root, id_storageList, &storageL) != 0) {
            ok = 0;
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_rsStorageList);
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_usedList, &usedL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_rsUsedList);
            ok = 0;
        }
        if (GCFStruct_GetNextFV4Name(msg->root, id_totalList, &totalL) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_rsTotalList);
            ok = 0;
        }
    }
    if (ok == 0)
        return 0;
    if (GCFStruct_CountListElements(storageL, &nStorage) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_rsCountStorage);
        ok = 0;
    }
    if (GCFStruct_CountListElements(usedL, &nUsed) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_rsCountUsed);
        ok = 0;
    }
    if (GCFStruct_CountListElements(totalL, &nTotal) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_rsCountTotal);
        ok = 0;
    } else if (nUsed != nTotal) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_rsCountDiffer);
        ok = 0;
    }
    if (nStorage == 1 && nUsed > 1)
        flag = 1;
    if (flag) {
        if (nUsed != 3) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_rsStorageCount);
            ok = 0;
        }
    } else if (nStorage != nUsed) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_rsUsedCount);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    if (nUsed != 0) {
        storageL = (struct RcssNode *)storageL->value;
        usedL = (struct RcssNode *)usedL->value;
        totalL = (struct RcssNode *)totalL->value;
        i = 0;
        while ((usedL != 0) & (i < 3)) {
            struct RcssNode *next;

            if (storageL != 0) {
                storage = RcssEnum_ToValue(Rcss_smsStorageEnum, (const char *)storageL->value);
                storageL = storageL->next;
            }
            s->grc->data.sms[i].storage = storage;
            s->grc->data.sms[i].used = usedL->value;
            next = usedL->next;
            usedL = next;
            s->grc->data.sms[i].total = totalL->value;
            totalL = totalL->next;
            i++;
        }
    }
    if (ok != 0) {
        if (GRemote_onSendResp(s->grc, 0xa6, s->grc->data.sms, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_rsResp);
            ok = 0;
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
