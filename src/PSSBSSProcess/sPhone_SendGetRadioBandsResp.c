/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendIdentListFV(void *list, const char *ident) __asm__("FUN_08047388");
int GCFStruct_AppendFV(void *gcf, void *list) __asm__("FUN_080471ac");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int sPhone_SendGetRadioBandsResp(struct sPhone *p, void *resp, unsigned int bands, const char *result) __asm__("FUN_0812a470");

extern const char msg_rbInvalid[] __asm__("s_08322918");
extern const char id_bands[] __asm__("s_0832294c");
extern const char msg_rbInit[] __asm__("s_08322954");
extern const char band_1[] __asm__("s_08322994");
extern const char msg_rbAppend[] __asm__("s_083229b0");
extern const char band_8[] __asm__("s_083229f8");
extern const char band_2[] __asm__("s_08322a14");
extern const char band_4[] __asm__("s_08322a30");
extern const char msg_rbAddList[] __asm__("s_08322a4c");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_rbIdent[] __asm__("s_08322a8c");
extern const char msg_rbSend[] __asm__("s_08322ad0");

int sPhone_SendGetRadioBandsResp(struct sPhone *p, void *resp, unsigned int bands, const char *result)
{
    int err = 0;
    void *list = 0;

    if (p == 0)
        err = 1;
    else {
        if (resp == 0 || result == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rbInvalid);
            err = 1;
        } else if (GCFStruct_InitListFV(&list, id_bands) != 0) {
            CDispatcher_SendError2Router(p->owner, msg_rbInit);
            err = 1;
        } else {
            __asm__ volatile ("" : : "r" (err));
            if ((bands & 1) && GCFStruct_AppendIdentListFV(list, band_1) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_rbAppend);
            }
            if ((bands & 8) && GCFStruct_AppendIdentListFV(list, band_8) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_rbAppend);
            }
            if ((bands & 2) && GCFStruct_AppendIdentListFV(list, band_2) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_rbAppend);
            }
            if ((bands & 4) && GCFStruct_AppendIdentListFV(list, band_4) != 0) {
                __asm__ volatile ("" : : "r" (bands));
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_rbAppend);
            }
            if (err == 0) {
                if (GCFStruct_AppendFV(resp, list) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rbAddList);
                    err = 1;
                } else if (GCFStruct_AppendIdentFV(resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rbIdent);
                    err = 1;
                } else if (CDispatcher_SendGCFStruct2Router(p->owner, resp) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rbSend);
                    err = 1;
                }
            }
            if (err != 0)
                GCFStruct_FreeFV(list);
        }
    }
    return err;
}
