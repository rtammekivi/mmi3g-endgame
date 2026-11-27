/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xa24 - 0x8];
    char pb[4];
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void AppleIphone_UrcCpbs(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819def4");

void AppleIphone_UrcCpbs(struct AppleIphone *h, char **line, int *status)
{
    struct GPhoneSrv *srv = h->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(h->pb, line, status));
}
