/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a7058(void *sms, char **line, int *status) __asm__("FUN_081a7058");

void Mds_UrcCmgs(struct Mds *h, char **line, int *status) __asm__("FUN_0817b70c");

void Mds_UrcCmgs(struct Mds *h, char **line, int *status)
{
    FUN_081a7058(h->sms, line, status);
}
