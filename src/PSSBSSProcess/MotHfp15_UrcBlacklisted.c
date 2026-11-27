/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    int code;
    char pad14[0x24c - 0x14];
    char job[0x574 - 0x24c];
    char ring[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
void MotHfp15_UrcOk(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_081954f8");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");

void MotHfp15_UrcBlacklisted(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_081956a4");

void MotHfp15_UrcBlacklisted(struct MotHfp15 *h, char **line, int *status)
{
    if (GPhoneJob_GetState(h->job) == 3 && h->code == 10)
        MotHfp15_UrcOk(h, line, status);
    GPhoneSrv_SelectLine(h->srv, 6);
    FUN_081a240c(h->ring);
}
