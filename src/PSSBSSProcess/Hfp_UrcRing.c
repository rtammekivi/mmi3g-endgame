/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2f0 - 0x8];
    char timer[0x380 - 0x2f0];
    char ind[4];
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Hfp_UrcRing(struct Hfp *h, char **line, int *status) __asm__("FUN_08170c30");

void Hfp_UrcRing(struct Hfp *h, char **line, int *status)
{
    GPhoneSrv_SetLineState(h->srv, 1, 4);
    GPhoneInd_AtStart(h->ind);
    Timer_Start(h->timer, 5500);
}
