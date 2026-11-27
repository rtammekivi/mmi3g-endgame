/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SetParam15(struct GPhoneSrv *s, int v) __asm__("FUN_0815b014");

void Mot_IndBattChg(struct Mot *h, unsigned int n, int a, int v) __asm__("FUN_08190994");

void Mot_IndBattChg(struct Mot *h, unsigned int n, int a, int v)
{
    GPhoneSrv_SetParam15(h->srv, v);
}
