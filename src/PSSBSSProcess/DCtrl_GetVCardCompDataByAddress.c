/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl {
    void *owner;
    char pad4[0x50 - 4];
    void *compList;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_LL_search(void *list, void *item, const void *key, void *cmp) __asm__("FUN_08047fe4");
int sDCtrl_CompareVCardAddress(void *comp, const char *address) __asm__("FUN_080b5c70");
int DCtrl_GetVCardCompDataByAddress(struct DCtrl *d, const char *address, void **ppCompData) __asm__("FUN_080b5818");

extern const char msg_badKey[] __asm__("s_082d45d0");
extern const char msg_badOut[] __asm__("s_082d4610");
extern const char msg_unknown[] __asm__("s_082d4654");

int DCtrl_GetVCardCompDataByAddress(struct DCtrl *d, const char *address, void **ppCompData)
{
    int ret = 1;
    void *comp = 0;

    if (d != 0) {
        if (address == 0)
            CDispatcher_SendError2Router(d->owner, msg_badKey);
        else if (ppCompData == 0)
            CDispatcher_SendError2Router(d->owner, msg_badOut);
        else if (StarRec_LL_search(d->compList, &comp, address, sDCtrl_CompareVCardAddress) != 0)
            CDispatcher_SendError2Router(d->owner, msg_unknown);
        else {
            ret = 0;
            *ppCompData = comp;
        }
    }
    return ret;
}
