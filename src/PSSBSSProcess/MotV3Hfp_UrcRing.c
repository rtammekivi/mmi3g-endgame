/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2fc - 0x8];
    char timer[0x380 - 0x2fc];
    char ind[4];
};

int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void MotV3Hfp_UrcRing(struct MotV3Hfp *h, char **line, int *status) __asm__("FUN_0818fd48");

void MotV3Hfp_UrcRing(struct MotV3Hfp *h, char **line, int *status)
{
    GPhoneSrv_SetLineState(h->srv, 1, 4);
    GPhoneInd_AtStart(h->ind);
    Timer_Start(h->timer, 5500);
}
