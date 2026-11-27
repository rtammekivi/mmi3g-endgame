/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSlccList {
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    char data[0x154 - 0x04];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneSlccList_DeInit(struct GPhoneSlccList *l) __asm__("FUN_081a2858");
void *GPhoneSlccList_Get(struct GPhoneSlccList *l) __asm__("FUN_081a287e");
void GPhoneSlccList_Clear(struct GPhoneSlccList *l) __asm__("FUN_081a289c");

int GPhoneSlccList_DeInit(struct GPhoneSlccList *l)
{
    int ret = 0;

    if (!l->open)
        ret = -100;
    else
        l->open = 0;
    return ret;
}

void *GPhoneSlccList_Get(struct GPhoneSlccList *l)
{
    return l->valid ? l->data : 0;
}

void GPhoneSlccList_Clear(struct GPhoneSlccList *l)
{
    l->valid = 0;
    StarRec_PAL_memset(l->data, 0, sizeof l->data);
}
