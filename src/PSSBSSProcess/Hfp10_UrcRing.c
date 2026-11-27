/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x354 - 0x8];
    char timer[0x418 - 0x354];
    char ind[4];
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Hfp10_UrcRing(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08173690");

void Hfp10_UrcRing(struct Hfp10 *h, char **line, int *status)
{
    GPhoneSrv_SetLineState(h->srv, 1, 4);
    GPhoneInd_AtStart(h->ind);
    Timer_Start(h->timer, 10000);
}
