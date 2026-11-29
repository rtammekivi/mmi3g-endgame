/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
};

extern const char fmt_field[] __asm__("d_082bfe2c");
extern const char msg_field[] __asm__("s_082bfdc4");
extern const char msg_ds[] __asm__("s_082bfdf4");
extern const char msg_sprintf[] __asm__("s_082bfe30");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int dynstring_sprintf(void *ds, const char *fmt, ...) __asm__("FUN_080fc65c");

int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash) __asm__("FUN_080a2408");

int sVCardDyn_AddFieldForHashing(struct VCardDyn *vc, const char *pField, void *pDSStringToHash)
{
    int ret = 1;

    if (vc == 0)
        ret = 5;
    else if (pField == 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_field);
    } else if (pDSStringToHash == 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_ds);
    } else if (dynstring_sprintf(pDSStringToHash, fmt_field, pField) != 0) {
        ret = 5;
        CDispatcher_SendError2Router(vc->owner, msg_sprintf);
    }
    return ret;
}
