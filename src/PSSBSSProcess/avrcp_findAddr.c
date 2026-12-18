/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_LL_getFirst(void *list, void *item) __asm__("FUN_080480fc");
int StarRec_LL_getNext(void *list, void *item) __asm__("FUN_08047e5c");

struct avrcp_addrItem {
    int state;
    char pad4[8];
    char addr[1];
};

struct avrcp_addrItem *avrcp_findAddr(const char *addr, void *list) __asm__("FUN_081db52c");

struct avrcp_addrItem *avrcp_findAddr(const char *addr, void *list)
{
    struct avrcp_addrItem *item = 0;
    int found = 0;
    int i = 0;
    int len, bad, ret;

    if (addr != 0) {
        len = StarRec_PAL_strlen(addr);
        if (StarRec_LL_getFirst(list, &item) == 0) {
            do {
                if (item->state == 1 && len == StarRec_PAL_strlen(item->addr)) {
                    bad = 0;
                    for (i = 0; i < len; i++) {
                        if (bad)
                            continue;
                        if (((unsigned)((addr[i] & 0xdf) - 'A') <= 5 && (addr[i] & 0xdf) == (item->addr[i] & 0xdf))
                            || ((unsigned char)(addr[i] - '0') <= 9 && addr[i] == item->addr[i])
                            || (addr[i] == ':' && item->addr[i] == ':'))
                            continue;
                        bad = 1;
                        break;
                    }
                    if (!bad)
                        found = 1;
                }
                ret = StarRec_LL_getNext(list, &item);
            } while (ret == 0 && found != 1);
        }
    }
    if (found != 1)
        item = 0;
    return item;
}
