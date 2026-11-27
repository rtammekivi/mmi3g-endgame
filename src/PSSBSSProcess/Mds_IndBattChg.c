/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void Mds_IndBattChg(struct Mds *h, unsigned int n, int a, int v) __asm__("FUN_08178a1c");

void Mds_IndBattChg(struct Mds *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
