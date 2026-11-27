/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x83c - 0x8];
    char pb[4];
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void Mot_UrcCpbs(struct Mot *d, char **p, int *status) __asm__("FUN_08191eb4");

void Mot_UrcCpbs(struct Mot *d, char **p, int *status)
{
    struct GPhoneSrv *srv = d->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(d->pb, p, status));
}
