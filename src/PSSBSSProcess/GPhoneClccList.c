/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneClccList {
    unsigned int open : 1;
    unsigned int valid : 1;
    unsigned int : 30;
    char data[0x150 - 0x04];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneClccList_DeInit(struct GPhoneClccList *l) __asm__("FUN_081a2510");
void *GPhoneClccList_Get(struct GPhoneClccList *l) __asm__("FUN_081a2536");
void GPhoneClccList_Clear(struct GPhoneClccList *l) __asm__("FUN_081a2554");

int GPhoneClccList_DeInit(struct GPhoneClccList *l)
{
    int ret = 0;

    if (!l->open)
        ret = -100;
    else
        l->open = 0;
    return ret;
}

void *GPhoneClccList_Get(struct GPhoneClccList *l)
{
    return l->valid ? l->data : 0;
}

void GPhoneClccList_Clear(struct GPhoneClccList *l)
{
    l->valid = 0;
    StarRec_PAL_memset(l->data, 0, sizeof l->data);
}
