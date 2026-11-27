/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneInd {
    unsigned int started : 1;
    unsigned int : 31;
    char pad04[0x10 - 0x04];
    char at[0x50 - 0x10];
    char tab[0x124 - 0x50];
};

int GPhoneAtReq_DeInit(void *at) __asm__("FUN_08167c00");
int GPhoneIndTab_DeInit(void *t) __asm__("FUN_081a1a70");

int GPhoneInd_DeInit(struct GPhoneInd *ind) __asm__("FUN_08167764");

int GPhoneInd_DeInit(struct GPhoneInd *ind)
{
    int ret = -100;

    if (ind->started) {
        ind->started = 0;
        ret = GPhoneAtReq_DeInit(ind->at);
        GPhoneIndTab_DeInit(ind->tab);
    }
    return ret;
}
