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

struct RcssAbNumber {
    char number[44];
    int type;
    int category[13];
};

struct RcssAbEntry {
    int entryId;
    int hash;
    int book;
    char generalInfo[82];
    char firstName[41];
    char lastName[41];
    int count;
    struct RcssAbNumber *numbers;
    int posValid;
    int position;
};

int RcssEnum_ToValue(const struct RcssEnum *t, const char *name) __asm__("FUN_08107b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int RcssMsg_GetInteger(void *gcf, const char *key, int *out) __asm__("FUN_08107bd8");
int RcssMsg_ParseIdentList(int *out, struct RcssNode *gcf, int max) __asm__("FUN_08107c90");
int GCFStruct_GetNextFV4Name(struct RcssNode *root, const char *name, struct RcssNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct RcssNode *node, int *count) __asm__("FUN_080492d0");
int RcssMsgReceive_AbEntry(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssAbEntry *e) __asm__("FUN_0810d5d8");

extern const struct RcssEnum Rcss_pbTypeEnum[] __asm__("d_08304050");
extern const char id_abEntryId[] __asm__("s_082faef4");
extern const char id_abeHash[] __asm__("s_082fd1f8");
extern const char id_abeBook[] __asm__("s_082fa83c");
extern const char id_abeGeneralInfo[] __asm__("s_082fd24c");
extern const char id_abeFirstName[] __asm__("s_082fd25c");
extern const char id_abeLastName[] __asm__("s_082fd268");
extern const char id_abePosValid[] __asm__("s_082fd274");
extern const char id_abePosition[] __asm__("s_082fd284");
extern const char id_abeNumberList[] __asm__("s_082f6b90");
extern const char id_abeTypeList[] __asm__("s_082f9b20");
extern const char id_abeCategoryList[] __asm__("s_082fb1ec");
extern const char msg_abeInvalid[] __asm__("s_082fd194");
extern const char msg_abeEntryId[] __asm__("s_082fd1c0");
extern const char msg_abeBook[] __asm__("s_082fd200");
extern const char msg_abeTypeGet[] __asm__("s_082fd290");
extern const char msg_abeCategoryGet[] __asm__("s_082fd2d8");
extern const char msg_abeNumberCount[] __asm__("s_082fd324");
extern const char msg_abeTypeCount[] __asm__("s_082fd370");
extern const char msg_abeTypeSize[] __asm__("s_082fd3bc");
extern const char msg_abeCategoryCount[] __asm__("s_082fd400");
extern const char msg_abeCategorySize[] __asm__("s_082fd450");
extern const char msg_abeAlloc[] __asm__("s_082fd498");

int RcssMsgReceive_AbEntry(struct RcssSrv *s, struct RcssMsgIn *msg, struct RcssAbEntry *e)
{
    const char *str = 0;
    struct RcssNode *numberL = 0;
    struct RcssNode *typeL = 0;
    struct RcssNode *categoryL = 0;
    int n = 0;
    int ok = 1;
    unsigned int i;

    if (s == 0)
        ok = 0;
    else if (msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_abeInvalid);
        ok = 0;
    } else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        if (RcssMsg_GetInteger(msg, id_abEntryId, &e->entryId) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_abeEntryId);
        RcssMsg_GetInteger(msg, id_abeHash, &e->hash);
        if (GCFStruct_GetIdentifier(msg, id_abeBook, &str) != 0)
            CDispatcher_SendInfo2Router(s->owner, msg_abeBook);
        else
            e->book = RcssEnum_ToValue(Rcss_pbTypeEnum, str);
        str = 0;
        if (GCFStruct_GetString(msg, id_abeGeneralInfo, &str) == 0)
            StarRec_PAL_strncpy(e->generalInfo, str, 81);
        str = 0;
        if (GCFStruct_GetString(msg, id_abeFirstName, &str) == 0)
            StarRec_PAL_strncpy(e->firstName, str, 40);
        str = 0;
        if (GCFStruct_GetString(msg, id_abeLastName, &str) == 0)
            StarRec_PAL_strncpy(e->lastName, str, 40);
        if (RcssMsg_GetInteger(msg, id_abePosValid, &e->posValid) != 0)
            e->posValid = 0;
        RcssMsg_GetInteger(msg, id_abePosition, &e->position);
        if (ok != 0 && GCFStruct_GetNextFV4Name(msg->root, id_abeNumberList, &numberL) == 0) {
            if (GCFStruct_GetNextFV4Name(msg->root, id_abeTypeList, &typeL) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_abeTypeGet);
                ok = 0;
            } else if (GCFStruct_GetNextFV4Name(msg->root, id_abeCategoryList, &categoryL) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_abeCategoryGet);
                ok = 0;
            } else if (GCFStruct_CountListElements(numberL, &n) != 0) {
                if (s != 0)
                    CDispatcher_SendError2Router(s->owner, msg_abeNumberCount);
                ok = 0;
            } else {
                e->count = n;
                if (GCFStruct_CountListElements(typeL, &n) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_abeTypeCount);
                    ok = 0;
                } else if (n != e->count) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_abeTypeSize);
                    ok = 0;
                } else if (GCFStruct_CountListElements(categoryL, &n) != 0) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_abeCategoryCount);
                    ok = 0;
                } else if (n != e->count) {
                    if (s != 0)
                        CDispatcher_SendError2Router(s->owner, msg_abeCategorySize);
                    ok = 0;
                } else if (n != 0) {
                    e->numbers = internStarRec_PAL_calloc(n, sizeof(*e->numbers));
                    if (e->numbers == 0) {
                        if (s != 0)
                            CDispatcher_SendError2Router(s->owner, msg_abeAlloc);
                        ok = 0;
                    } else {
                        StarRec_PAL_memset(e->numbers, 0, e->count * sizeof(*e->numbers));
                        e->count = i = 0;
                        numberL = numberL->value;
                        typeL = typeL->value;
                        categoryL = categoryL->value;
                        if (numberL != 0) {
                            do {
                                if (StarRec_PAL_strlen(numberL->value) != 0) {
                                    e->count++;
                                    StarRec_PAL_strncpy(e->numbers[i].number, numberL->value, 40);
                                    e->numbers[i].type = (int)typeL->value;
                                    RcssMsg_ParseIdentList(e->numbers[i].category, categoryL, 13);
                                }
                                i++;
                                numberL = numberL->next;
                                typeL = typeL->next;
                                categoryL = categoryL->next;
                            } while (numberL != 0);
                        }
                    }
                }
            }
        }
    }
    if (ok != 0)
        return 3;
    return 0;
}
