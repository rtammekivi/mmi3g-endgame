/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct HfpClip {
    char number[0xa4];
    unsigned int type;
    char name[4];
};

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x2f0 - 0x8];
    char timer[0x380 - 0x2f0];
    char ind[0x4a4 - 0x380];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), struct HfpClip **clip, int a, int b) __asm__("FUN_081a2578");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Hfp_UrcClip(struct Hfp *h, char **line, int *status) __asm__("FUN_08170830");

void Hfp_UrcClip(struct Hfp *h, char **line, int *status)
{
    struct HfpClip *clip = 0;

    FUN_081a2578(h->clip, line, status, gsm0_To_utf8, &clip, 0, 0);
    if (clip != 0) {
        if (GPhoneInd_GetValue(h->ind, 0) <= 0)
            GPhoneSrv_SetLine(h->srv, 1, clip->number, clip->type, clip->name);
        GPhoneInd_AtStart(h->ind);
        Timer_Start(h->timer, 5500);
    } else {
        *status = 2;
    }
}
