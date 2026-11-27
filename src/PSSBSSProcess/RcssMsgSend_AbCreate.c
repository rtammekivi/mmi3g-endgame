/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "rcssmsg.h"

struct RcssEnum;

struct RcssAbNumber {
    char number[44];
    int numType;
    int category[13];
};

struct RcssAbEntry {
    char pad0[8];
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
int RcssMsgSend_AbCreate(struct RcssSrv *s, struct RcssAbEntry *e) __asm__("FUN_08113aac");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char msg_acNoServer[] __asm__("s_08302c0c");
extern const char msg_acParam[] __asm__("s_08302c40");
extern const char id_acSuffix[] __asm__("s_082f4a38");
extern const char msg_acNoGcf[] __asm__("s_08302c68");
extern const char msg_acType[] __asm__("s_08302c90");
extern const char id_acPhonebook[] __asm__("s_082fa83c");
extern const char msg_acTypeAppend[] __asm__("s_08302cc4");
extern const char id_acFirstName[] __asm__("s_082fd25c");
extern const char msg_acFirstName[] __asm__("s_08302d04");
extern const char id_acLastName[] __asm__("s_082fd268");
extern const char msg_acLastName[] __asm__("s_08302d40");
extern const char id_acNumberList[] __asm__("s_082f6b90");
extern const char msg_acNumList[] __asm__("s_08302d7c");
extern const char id_acTypeList[] __asm__("s_082f9b20");
extern const char msg_acTypeList[] __asm__("s_08302dbc");
extern const char id_acCategoryList[] __asm__("s_082fb1ec");
extern const char msg_acCatList[] __asm__("s_08302dfc");
extern const char msg_acNumber[] __asm__("s_08302e40");
extern const char msg_acNumType[] __asm__("s_08302e78");
extern const char msg_acCatCreate[] __asm__("s_08302eb0");
extern const char msg_acCatAppend[] __asm__("s_08302ee4");
extern const char msg_acNumFV[] __asm__("s_08302f24");
extern const char msg_acTypeFV[] __asm__("s_08302f64");
extern const char msg_acCatFV[] __asm__("s_08302fa0");
extern const char msg_acSend[] __asm__("s_08302fe0");

int RcssMsgSend_AbCreate(struct RcssSrv *s, struct RcssAbEntry *e)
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
        CDispatcher_SendError2Router(s->owner, msg_acNoServer);
        ok = 0;
    } else if (e == 0) {
        CDispatcher_SendError2Router(s->owner, msg_acParam);
        ok = 0;
    }
    if (ok == 0)
        return 0;
    StarRec_PAL_strcpy(dst, s->server);
    StarRec_PAL_strcat(dst, id_acSuffix);
    gcf = GcfClient_GetGcfStruct(s, dst);
    if (gcf == 0) {
        if (s != 0)
            CDispatcher_SendError2Router(s->owner, msg_acNoGcf);
        ok = 0;
    } else {
        type = RcssEnum_ToName(Rcss_pbTypeEnum, e->storage);
        if (type == 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acType);
            ok = 0;
        } else if (GCFStruct_AppendIdentFV(gcf, id_acPhonebook, type) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acTypeAppend);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_acFirstName, e->firstName) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acFirstName);
            ok = 0;
        } else if (GCFStruct_AppendStringFV(gcf, id_acLastName, e->lastName) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acLastName);
            ok = 0;
        } else if (GCFStruct_InitListFV(&numList, id_acNumberList) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acNumList);
            ok = 0;
        } else if (GCFStruct_InitListFV(&typeList, id_acTypeList) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acTypeList);
            ok = 0;
        } else if (GCFStruct_InitListFV(&catList, id_acCategoryList) != 0) {
            if (s != 0)
                CDispatcher_SendError2Router(s->owner, msg_acCatList);
            ok = 0;
        } else {
            for (i = 0; i < e->numCount; i++) {
                if (StringList_Append(numList, e->nums[i].number) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_acNumber);
                    ok = 0;
                    break;
                }
                if (GCFStruct_AppendIntListFV(typeList, e->nums[i].numType) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_acNumType);
                    ok = 0;
                    break;
                }
                cat = RcssMsg_BuildIdentList(e->nums[i].category, 13);
                if (cat == 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_acCatCreate);
                    ok = 0;
                    break;
                }
                if (GCFStruct_AppendListFV(catList, cat) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_acCatAppend);
                    ok = 0;
                    break;
                }
            }
        }
        if (ok != 0) {
            if (GCFStruct_AppendFV(gcf, numList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_acNumFV);
                ok = 0;
            } else if (GCFStruct_AppendFV(gcf, typeList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_acTypeFV);
                ok = 0;
            } else if (GCFStruct_AppendFV(gcf, catList) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_acCatFV);
                ok = 0;
            } else if (RemoteCtrl_SendGcfMsg(s, gcf) == 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_acSend);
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
