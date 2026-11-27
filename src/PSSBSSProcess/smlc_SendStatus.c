/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "wbxml.h"

struct smlc_item {
    char pad00[0x30];
    struct wbxml_in data;
};

struct smlc_out {
    char pad00[0x0c];
    struct smlc_item *item;
};

extern struct smlc_out smlc_out __asm__("d_083d46cc");
extern const char str_zero[] __asm__("d_082e5f30");

struct smlc_item *smlc_ItemStatus(void *cmd, unsigned short status) __asm__("FUN_080d92d0");
unsigned char wbxml_StrCmp(struct wbxml_in *s, const char *b) __asm__("FUN_080da1f4");
int smlc_ItemSend(void *item, int flush) __asm__("FUN_080d94b4");

int smlc_SendStatus(void *cmd, unsigned short status) __asm__("FUN_080d9734");

int smlc_SendStatus(void *cmd, unsigned short status)
{
    int ret;

    smlc_out.item = smlc_ItemStatus(cmd, status);
    if (smlc_out.item == 0)
        return 12;
    if (wbxml_StrCmp(&smlc_out.item->data, str_zero) == 0)
        return 0;
    ret = smlc_ItemSend(smlc_out.item, 0);
    if (ret == 0 || ret == 2)
        smlc_out.item = 0;
    return ret;
}
