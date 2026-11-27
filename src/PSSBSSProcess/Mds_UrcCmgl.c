/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a6e04(void *sms, char **line, int *status) __asm__("FUN_081a6e04");

void Mds_UrcCmgl(struct Mds *h, char **line, int *status) __asm__("FUN_0817b6d4");

void Mds_UrcCmgl(struct Mds *h, char **line, int *status)
{
    FUN_081a6e04(h->sms, line, status);
}
