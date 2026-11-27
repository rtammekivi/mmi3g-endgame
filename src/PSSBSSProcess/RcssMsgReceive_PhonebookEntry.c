/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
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
struct GRemoteCtrl_Elem *GRemoteCtrl_Elem(struct GRemoteCtrl *grc, unsigned int i) __asm__("FUN_081075b0");
int RcssMsgReceive_PhonebookEntry(struct RcssSrv *s, struct RcssMsgIn *msg) __asm__("FUN_0810be60");

extern const struct RcssEnum Rcss_identEnum[] __asm__("d_08303fc8");
extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_peBook[] __asm__("s_082fa83c");
extern const char id_peIdent[] __asm__("s_082fa8b4");
extern const char id_pbIndexList[] __asm__("s_082f8230");
extern const char id_pbNumberList[] __asm__("s_082f6b90");
extern const char id_pbNumTypeList[] __asm__("s_082f6be8");
extern const char id_pbCategoryList[] __asm__("s_082fb1ec");
extern const char id_pbNameList[] __asm__("s_082f6c4c");
extern const char id_pbEntryIdList[] __asm__("s_082fb2a4");
extern const char id_pbTimestampList[] __asm__("s_082f8aa4");
extern const char id_pbEntryTypeList[] __asm__("s_082fb364");
extern const char id_pbMotherIdList[] __asm__("s_082fb3cc");
extern const char msg_pbInvalid[] __asm__("s_082faf9c");
extern const char msg_pbBook[] __asm__("s_082fafd0");
extern const char msg_pbIdent[] __asm__("s_082fb038");
extern const char msg_pbEmpty[] __asm__("s_082fb088");
extern const char msg_pbIndexGet[] __asm__("s_082fb0f4");
extern const char msg_pbNumberGet[] __asm__("s_082fb144");
extern const char msg_pbNumTypeGet[] __asm__("s_082fb194");
extern const char msg_pbCategoryGet[] __asm__("s_082fb1fc");
extern const char msg_pbNameGet[] __asm__("s_082fb254");
extern const char msg_pbEntryIdGet[] __asm__("s_082fb2b4");
extern const char msg_pbTimestampGet[] __asm__("s_082fb30c");
extern const char msg_pbEntryTypeGet[] __asm__("s_082fb374");
extern const char msg_pbMotherIdGet[] __asm__("s_082fb3dc");
extern const char msg_pbIndexCount[] __asm__("s_082fb434");
extern const char msg_pbIndexSize[] __asm__("s_082fb488");
extern const char msg_pbNumberCount[] __asm__("s_082fb4cc");
extern const char msg_pbNumberSize[] __asm__("s_082fb520");
extern const char msg_pbNumTypeCount[] __asm__("s_082fb570");
extern const char msg_pbNumTypeSize[] __asm__("s_082fb5c8");
extern const char msg_pbCategoryCount[] __asm__("s_082fb61c");
extern const char msg_pbCategorySize[] __asm__("s_082fb670");
extern const char msg_pbNameCount[] __asm__("s_082fb6c4");
extern const char msg_pbNameSize[] __asm__("s_082fb714");
extern const char msg_pbEntryTypeCount[] __asm__("s_082fb764");
extern const char msg_pbEntryTypeSize[] __asm__("s_082fb7bc");
extern const char msg_pbEntryIdCount[] __asm__("s_082fb810");
extern const char msg_pbEntryIdSize[] __asm__("s_082fb864");
extern const char msg_pbMotherIdCount[] __asm__("s_082fb8b4");
extern const char msg_pbMotherIdSize[] __asm__("s_082fb908");
extern const char msg_pbTimestampCount[] __asm__("s_082fb95c");
extern const char msg_pbTimestampSize[] __asm__("s_082fb9b4");
extern const char msg_pbResp[] __asm__("s_082fba08");

int RcssMsgReceive_PhonebookEntry(struct RcssSrv *s, struct RcssMsgIn *msg)
{
    const char *book = 0;
    int *ident = 0;
    struct RcssNode *indexL = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *numTypeL = 0;
    struct RcssNode *categoryL = 0;
    struct RcssNode *nameL = 0;
    struct RcssNode *entryIdL = 0;
    struct RcssNode *timestampL = 0;
    struct RcssNode *entryTypeL = 0;
    struct RcssNode *motherIdL = 0;
    int n = 0;
    int m = 0;
    int ok = 1;
    int type;
    unsigned int i;
    struct GRemoteCtrl_Elem *e;

    if (s == 0) {
        ok = 0;
        goto out;
    }
    if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_pbInvalid);
        ok = 0;
        goto out;
    }
    type = s->grc->cfg.f5c;
    if (GCFStruct_GetIdentifier(msg, id_peBook, &book) != 0)
        CDispatcher_SendInfo2Router(s->owner, msg_pbBook);
    else
        type = RcssEnum_ToValue(Rcss_pbTypeEnum, book);
    if (GCFStruct_GetInteger(msg, id_peIdent, &ident) != 0) {
        if (msg->type == 4) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbIdent);
            ok = 0;
        } else if (s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_pbEmpty);
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbIndexList, &indexL) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_pbIndexGet);
        ok = 0;
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbNumberList, &numberL) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_pbNumberGet);
        ok = 0;
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbNumTypeList, &numTypeL) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_pbNumTypeGet);
        ok = 0;
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbCategoryList, &categoryL) != 0) {
        if (s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_pbCategoryGet);
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbNameList, &nameL) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_pbNameGet);
        ok = 0;
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbEntryIdList, &entryIdL) != 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_pbEntryIdGet);
        ok = 0;
        goto out;
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbTimestampList, &timestampL) != 0) {
        if (s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_pbTimestampGet);
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbEntryTypeList, &entryTypeL) != 0) {
        if (s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_pbEntryTypeGet);
    }
    if (GCFStruct_GetNextFV4Name(msg->root, id_pbMotherIdList, &motherIdL) != 0) {
        if (s != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_pbMotherIdGet);
    }
    if (indexL != 0) {
        if (GCFStruct_CountListElements(indexL, &n) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbIndexCount);
            ok = 0;
            goto out;
        }
        if (n > 100) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbIndexSize);
            ok = 0;
            goto out;
        }
    }
    if (numberL != 0) {
        if (GCFStruct_CountListElements(numberL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNumberCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNumberSize);
            ok = 0;
            goto out;
        }
    }
    if (numTypeL != 0) {
        if (GCFStruct_CountListElements(numTypeL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNumTypeCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNumTypeSize);
            ok = 0;
            goto out;
        }
    }
    if (categoryL != 0) {
        if (GCFStruct_CountListElements(categoryL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbCategoryCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbCategorySize);
            ok = 0;
            goto out;
        }
    }
    if (nameL != 0) {
        if (GCFStruct_CountListElements(nameL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNameCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbNameSize);
            ok = 0;
            goto out;
        }
    }
    if (entryTypeL != 0) {
        if (GCFStruct_CountListElements(entryTypeL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEntryTypeCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEntryTypeSize);
            ok = 0;
            goto out;
        }
    }
    if (entryIdL != 0) {
        if (GCFStruct_CountListElements(entryIdL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEntryIdCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbEntryIdSize);
            ok = 0;
            goto out;
        }
    }
    if (motherIdL != 0) {
        if (GCFStruct_CountListElements(motherIdL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbMotherIdCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbMotherIdSize);
            ok = 0;
            goto out;
        }
    }
    if (timestampL != 0) {
        if (GCFStruct_CountListElements(timestampL, &m) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbTimestampCount);
            ok = 0;
            goto out;
        }
        if (n != m) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbTimestampSize);
            ok = 0;
            goto out;
        }
    }
    StarRec_PAL_memset(s->grc->data.rec, 0, sizeof(s->grc->data.rec));
    if (n != 0) {
        i = 0;
        indexL = indexL->value;
        if (numberL != 0)
            numberL = numberL->value;
        if (numTypeL != 0)
            numTypeL = numTypeL->value;
        if (categoryL != 0)
            categoryL = categoryL->value;
        if (nameL != 0)
            nameL = nameL->value;
        if (entryTypeL != 0)
            entryTypeL = entryTypeL->value;
        if (entryIdL != 0)
            entryIdL = entryIdL->value;
        if (motherIdL != 0)
            motherIdL = motherIdL->value;
        if (timestampL != 0)
            timestampL = timestampL->value;
        for (; indexL != 0; i++) {
            s->grc->data.rec[i].book = type;
            s->grc->data.rec[i].index = (int)indexL->value;
            if (numberL != 0)
                StarRec_PAL_strncpy(s->grc->data.rec[i].number, numberL->value, 40);
            if (numTypeL != 0)
                s->grc->data.rec[i].numType = (int)numTypeL->value;
            if (categoryL != 0)
                s->grc->data.rec[i].category = RcssEnum_ToValue(Rcss_identEnum, categoryL->value);
            if (nameL != 0)
                StarRec_PAL_strncpy(s->grc->data.rec[i].name, nameL->value, 80);
            if (entryIdL != 0)
                s->grc->data.rec[i].entryId = (int)entryIdL->value;
            if (timestampL != 0)
                StarRec_PAL_strncpy(s->grc->data.rec[i].timestamp, timestampL->value, 49);
            if (entryTypeL != 0)
                s->grc->data.rec[i].entryType = RcssEnum_ToValue(Rcss_pbTypeEnum, entryTypeL->value);
            if (motherIdL != 0)
                s->grc->data.rec[i].motherId = (int)motherIdL->value;
            indexL = indexL->next;
            if (numberL != 0)
                numberL = numberL->next;
            if (numTypeL != 0)
                numTypeL = numTypeL->next;
            if (categoryL != 0)
                categoryL = categoryL->next;
            if (nameL != 0)
                nameL = nameL->next;
            if (entryTypeL != 0)
                entryTypeL = entryTypeL->next;
            if (entryIdL != 0)
                entryIdL = entryIdL->next;
            if (motherIdL != 0)
                motherIdL = motherIdL->next;
            if (timestampL != 0)
                timestampL = timestampL->next;
        }
    }
    if (ok != 0) {
        e = GRemoteCtrl_Elem(s->grc, RcssEnum_ToValue(Rcss_pbTypeEnum, book));
        e->pb.prevIdent = e->ident;
        e->ident = *ident;
        if (GRemote_onSendResp(s->grc, 128, e, 0) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_pbResp);
            ok = 0;
        }
    }
out:
    if (ok != 0)
        return 3;
    return 0;
}
