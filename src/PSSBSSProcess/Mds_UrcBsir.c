/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1b4 - 0x8];
    unsigned char flags[4];
};

int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

void Mds_UrcBsir(struct Mds *h, char **line, int *status) __asm__("FUN_0817a770");

void Mds_UrcBsir(struct Mds *h, char **line, int *status)
{
    unsigned int v;

    GPhoneParse_UInt(line, status, &v, 0);
    if (*status == 1) {
        GPhoneSrv_SetParam6(h->srv, v != 0);
        GPhoneFlags_SetBit(h->flags, 3, v != 0);
    }
}
