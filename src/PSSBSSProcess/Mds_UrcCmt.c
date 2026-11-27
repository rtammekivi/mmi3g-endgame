/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x1bc];
    int cmt;
    char pad1c0[0xd1c - 0x1c0];
    char sms[4];
};

void FUN_081a7190(void *sms, char **line, int *status) __asm__("FUN_081a7190");

void Mds_UrcCmt(struct Mds *h, char **line, int *status) __asm__("FUN_0817b0d4");

void Mds_UrcCmt(struct Mds *h, char **line, int *status)
{
    h->cmt = 1;
    FUN_081a7190(h->sms, line, status);
}
