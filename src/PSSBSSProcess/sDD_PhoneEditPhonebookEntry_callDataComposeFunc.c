/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
};

struct DDReq {
    struct DD *dd;
    int index;
    const char *name;
    const char *number;
    int numberType;
    int category;
    int phonebook;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int PbType_toStr(int storage, const char **out) __asm__("FUN_08089bc4");
int PbCat_toStr(int v, const char **out) __asm__("FUN_08089b38");

extern const char msg_invalid_param[] __asm__("s_082965a0");
extern const char msg_typeString[] __asm__("s_082965f8");
extern const char key_phonebook[] __asm__("s_0829103c");
extern const char msg_phonebook[] __asm__("s_0829665c");
extern const char key_index[] __asm__("s_08296160");
extern const char msg_index[] __asm__("s_082966c8");
extern const char key_name[] __asm__("s_08291b90");
extern const char msg_name[] __asm__("s_08296730");
extern const char key_number[] __asm__("s_08296798");
extern const char msg_number[] __asm__("s_082967a0");
extern const char key_number_type[] __asm__("s_0829680c");
extern const char msg_number_type[] __asm__("s_08296818");
extern const char msg_categoryString[] __asm__("s_08296884");
extern const char key_category[] __asm__("s_082968e4");
extern const char msg_category[] __asm__("s_082968f0");

int sDD_PhoneEditPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, struct DDReq *pReq) __asm__("FUN_080885b0");

int sDD_PhoneEditPhonebookEntry_callDataComposeFunc(void *pCallGCFStruct, struct DDReq *pReq)
{
    int ret = 0;
    const char *str = 0;
    const char *cat = 0;

    if (pReq == 0)
        ret = 2;
    else if (pReq->dd == 0)
        ret = 2;
    else if (pCallGCFStruct == 0) {
        ret = 2;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_invalid_param);
    } else if (PbType_toStr(pReq->phonebook, &str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_typeString);
    } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_phonebook, str) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_phonebook);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_index, pReq->index) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_index);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_name, pReq->name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_name);
    } else if (GCFStruct_AppendStringFV(pCallGCFStruct, key_number, pReq->number) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_number);
    } else if (GCFStruct_AppendIntFV(pCallGCFStruct, key_number_type, pReq->numberType) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_number_type);
    } else if (PbCat_toStr(pReq->category, &cat) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_categoryString);
    } else if (GCFStruct_AppendIdentFV(pCallGCFStruct, key_category, cat) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pReq->dd->owner, msg_category);
    }
    return ret;
}
