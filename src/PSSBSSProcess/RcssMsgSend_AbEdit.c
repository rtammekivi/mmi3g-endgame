/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssAbNumber {
    char number[44];
    int numType;
    int category[13];
};

struct RcssAbEntry {
    int entryId;
    int hash;
    int storage;
    char pad0c[94 - 12];
    char firstName[41];
    char lastName[41];
    unsigned int numCount;
    struct RcssAbNumber *nums;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *GcfClient_GetGcfStruct(struct RcssSrv *s, const char *dst) __asm__("FUN_080fd22c");
const char *RcssEnum_ToName(const struct RcssEnum *t, int value) __asm__("FUN_08107bb0");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int StringList_Append(void *list, void *s) __asm__("FUN_08046a3c");
int GCFStruct_AppendIntListFV(void *list, int value) __asm__("FUN_08048d58");
void *RcssMsg_BuildIdentList(const int *ids, unsigned int n) __asm__("FUN_08107c10");
int GCFStruct_AppendListFV(void *list, void *sub) __asm__("FUN_08048834");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int RemoteCtrl_SendGcfMsg(struct RcssSrv *s, void *gcf) __asm__("FUN_080fd3e0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int RcssMsgSend_AbEdit(struct RcssSrv *s, struct RcssAbEntry *e) __asm__("FUN_08113dc0");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char msg_aeNoServer[] __asm__("s_08303010");
extern const char msg_aeParam[] __asm__("s_08303040");
extern const char id_aeSuffix[] __asm__("s_08303068");
extern const char msg_aeNoGcf[] __asm__("s_08303074");
extern const char msg_aeType[] __asm__("s_08303108");
extern const char id_aeEntryId[] __asm__("s_082faef4");
extern const char msg_aeEntryId[] __asm__("s_0830309c");
extern const char id_aeHash[] __asm__("s_082fd1f8");
extern const char msg_aeHash[] __asm__("s_083030d4");
extern const char id_aePhonebook[] __asm__("s_082fa83c");
extern const char msg_aeTypeAppend[] __asm__("s_0830313c");
extern const char id_aeFirstName[] __asm__("s_082fd25c");
extern const char msg_aeFirstName[] __asm__("s_08303178");
extern const char id_aeLastName[] __asm__("s_082fd268");
extern const char msg_aeLastName[] __asm__("s_083031b0");
extern const char id_aeNumberList[] __asm__("s_082f6b90");
extern const char msg_aeNumList[] __asm__("s_083031e8");
extern const char id_aeTypeList[] __asm__("s_082f9b20");
extern const char msg_aeTypeList[] __asm__("s_08303224");
extern const char id_aeCategoryList[] __asm__("s_082fb1ec");
extern const char msg_aeCatList[] __asm__("s_08303264");
extern const char msg_aeNumber[] __asm__("s_083032a8");
extern const char msg_aeNumType[] __asm__("s_083032dc");
extern const char msg_aeCatCreate[] __asm__("s_08303314");
extern const char msg_aeCatAppend[] __asm__("s_08303344");
extern const char msg_aeNumFV[] __asm__("s_08303380");
extern const char msg_aeTypeFV[] __asm__("s_083033bc");
extern const char msg_aeCatFV[] __asm__("s_083033f8");
extern const char msg_aeSend[] __asm__("s_08303438");

int RcssMsgSend_AbEdit(struct RcssSrv *s, struct RcssAbEntry *e)
{
    void *gcf = 0;
    int ok = 1;
    const char *type;
    void *cat;
    unsigned int i;
    char dst[52];
    void *numList = 0;
    void *typeList = 0;
    void *catList = 0;

    if (s == 0)
        return 0;
    if (s->server == 0) {
        CDispatcher_SendError2Router(s->owner, msg_aeNoServer);
        ok = 0;
    } else if (e == 0) {
        CDispatcher_SendError2Router(s->owner, msg_aeParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_aeSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_aeNoGcf);
        ok = 0;
    } else {
        if (GCFStruct_AppendIntFV(gcf, id_aeEntryId, e->entryId) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aeEntryId);
            ok = 0;
        } else if (GCFStruct_AppendIntFV(gcf, id_aeHash, e->hash) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aeHash);
            ok = 0;
        } else if ((type = RcssEnum_ToName(Rcss_pbTypeEnum, e->storage)) == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aeType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_aePhonebook, type) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_aeTypeAppend);
            ok = 0;
        }
        if (ok != 0) {
            if (GCFStruct_AppendStringFV(gcf, id_aeFirstName, e->firstName) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeFirstName);
                ok = 0;
            } else if (GCFStruct_AppendStringFV(gcf, id_aeLastName, e->lastName) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeLastName);
                ok = 0;
            } else if (GCFStruct_InitListFV(&numList, id_aeNumberList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeNumList);
                ok = 0;
            } else if (GCFStruct_InitListFV(&typeList, id_aeTypeList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeTypeList);
                ok = 0;
            } else if (GCFStruct_InitListFV(&catList, id_aeCategoryList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeCatList);
                ok = 0;
            } else {
                for (i = 0; i < e->numCount; i++) {
                    if (StringList_Append(numList, e->nums[i].number) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_aeNumber);
                        ok = 0;
                        break;
                    }
                    if (GCFStruct_AppendIntListFV(typeList, e->nums[i].numType) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_aeNumType);
                        ok = 0;
                        break;
                    }
                    cat = RcssMsg_BuildIdentList(e->nums[i].category, 13);
                    if (cat == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_aeCatCreate);
                        ok = 0;
                        break;
                    }
                    if (GCFStruct_AppendListFV(catList, cat) != 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_aeCatAppend);
                        ok = 0;
                        break;
                    }
                }
            }
        }
        if (ok != 0) {
            if (GCFStruct_AppendFV(gcf, numList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeNumFV);
                ok = 0;
            } else if (GCFStruct_AppendFV(gcf, typeList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeTypeFV);
                ok = 0;
            } else if (GCFStruct_AppendFV(gcf, catList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeCatFV);
                ok = 0;
            } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_aeSend);
                ok = 0;
            }
        }
        if (ok == 0)
            GCFStruct_FreeGCFStruct(gcf);
    }
    if (ok != 0)
        return 2;
    return 0;
}
