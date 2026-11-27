/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xd1c];
    char sms[4];
};

void FUN_081a8a84(void *sms, char **line, int *status) __asm__("FUN_081a8a84");

void Mds_UrcCmti(struct Mds *h, char **line, int *status) __asm__("FUN_0817b0f8");

void Mds_UrcCmti(struct Mds *h, char **line, int *status)
{
    FUN_081a8a84(h->sms, line, status);
}
