/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a70c0(void *sms, char **line, int *status) __asm__("FUN_081a70c0");

void Mds_UrcCmgw(struct Mds *h, char **line, int *status) __asm__("FUN_0817b728");

void Mds_UrcCmgw(struct Mds *h, char **line, int *status)
{
    FUN_081a70c0(h->sms, line, status);
}
