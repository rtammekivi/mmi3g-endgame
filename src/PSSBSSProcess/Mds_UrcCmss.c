/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7128(void *sms, char **line, int *status) __asm__("FUN_081a7128");

void Mds_UrcCmss(struct Mds *h, char **line, int *status) __asm__("FUN_0817b744");

void Mds_UrcCmss(struct Mds *h, char **line, int *status)
{
    FUN_081a7128(h->sms, line, status);
}
