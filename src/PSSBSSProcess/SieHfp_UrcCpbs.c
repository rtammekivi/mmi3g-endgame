/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x828 - 0x18];
    char pb[0x950 - 0x828];
    unsigned short pbFlags;
};

int FUN_081a3e64(void *pb, char **line, int *status) __asm__("FUN_081a3e64");
int GPhoneSrv_SetParam17(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815aee0");

void SieHfp_UrcCpbs(struct SieHfp *d, char **p, int *status) __asm__("FUN_08189ccc");

void SieHfp_UrcCpbs(struct SieHfp *d, char **p, int *status)
{
    struct GPhoneSrv *srv = d->srv;

    GPhoneSrv_SetParam17(srv, FUN_081a3e64(d->pb, p, status));
    if (d->req.code == 43)
        d->pbFlags |= 2;
}
