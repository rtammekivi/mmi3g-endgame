/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7390(void *sms, char **line, int *status) __asm__("FUN_081a7390");

void Mds_UrcPrompt(struct Mds *h, char **line, int *status) __asm__("FUN_0817c330");

void Mds_UrcPrompt(struct Mds *h, char **line, int *status)
{
    FUN_081a7390(h->sms, line, status);
}
