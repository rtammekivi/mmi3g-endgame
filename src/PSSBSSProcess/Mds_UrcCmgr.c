/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a6f0c(void *sms, char **line, int *status) __asm__("FUN_081a6f0c");

void Mds_UrcCmgr(struct Mds *h, char **line, int *status) __asm__("FUN_0817b6f0");

void Mds_UrcCmgr(struct Mds *h, char **line, int *status)
{
    FUN_081a6f0c(h->sms, line, status);
}
