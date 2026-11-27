/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    unsigned int started : 1;
    unsigned int : 31;
    int a;
    void *l;
    void *timer;
    char at[0x4c - 0x10];
    void *sem;
    char tab[0x124 - 0x50];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneIndTab_Init(void *t, void (*cb)(void *, int), void *ctx) __asm__("FUN_081a1a2c");
void GPhoneInd_TabChanged(void *ctx, int n) __asm__("FUN_08167b80");
int GPhoneAtReq_Init(void *at, void *timer, void (*cb)(void *), void *ctx) __asm__("FUN_08167ba4");
void GPhoneInd_AtCheck(void *ctx) __asm__("FUN_08167b14");

int GPhoneInd_Init(struct GPhoneInd *ind, void *timer, int a, void *l, void *sem) __asm__("FUN_081676dc");

int GPhoneInd_Init(struct GPhoneInd *ind, void *timer, int a, void *l, void *sem)
{
    int ret = -100;

    if (ind->started == 0) {
        if (l == 0)
            ret = -200;
        else {
            StarRec_PAL_memset(ind, 0, sizeof(*ind));
            ind->timer = timer;
            ind->a = a;
            ind->sem = sem;
            ind->l = l;
            GPhoneIndTab_Init(ind->tab, GPhoneInd_TabChanged, ind);
            ret = GPhoneAtReq_Init(ind->at, timer, GPhoneInd_AtCheck, ind);
            ind->started = 1;
        }
    }
    return ret;
}
