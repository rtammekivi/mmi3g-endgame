/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x898 - 0x8];
    char pb[4];
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void Hfp15_UrcCpbs(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818ce84");

void Hfp15_UrcCpbs(struct Hfp15 *d, char **p, int *status)
{
    struct GPhoneSrv *srv = d->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(d->pb, p, status));
}
