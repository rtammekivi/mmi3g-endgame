/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x7f8 - 0x8];
    char pb[4];
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void Hfp10_UrcCpbs(struct Hfp10 *h, char **line, int *status) __asm__("FUN_081729c8");

void Hfp10_UrcCpbs(struct Hfp10 *h, char **line, int *status)
{
    struct GPhoneSrv *srv = h->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(h->pb, line, status));
}
