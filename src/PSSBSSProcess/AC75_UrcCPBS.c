/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x118c - 0x1c];
    char pb[4];
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void AC75_UrcCPBS(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c6f0");

void AC75_UrcCPBS(struct AC75 *d, char **line, int *status)
{
    struct GPhoneSrv *srv = d->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(d->pb, line, status));
}
