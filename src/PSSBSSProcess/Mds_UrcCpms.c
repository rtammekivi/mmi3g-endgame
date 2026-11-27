/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a885c(void *sms, char **line, int *status) __asm__("FUN_081a885c");

void Mds_UrcCpms(struct Mds *h, char **line, int *status) __asm__("FUN_0817b5b8");

void Mds_UrcCpms(struct Mds *h, char **line, int *status)
{
    FUN_081a885c(h->sms, line, status);
}
