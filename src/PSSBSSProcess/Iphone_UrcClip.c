/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct IphoneClip {
    char number[0xa4];
    unsigned int type;
    char name[4];
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x98 - 0x8];
    int charset;
    char pad9c[0x350 - 0x9c];
    char timer[0x3d4 - 0x350];
    char ind[0x4f8 - 0x3d4];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), struct IphoneClip **clip, int a, int b) __asm__("FUN_081a2578");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Iphone_UrcClip(struct Iphone *h, char **line, int *status) __asm__("FUN_0819afd8");

void Iphone_UrcClip(struct Iphone *h, char **line, int *status)
{
    struct IphoneClip *clip = 0;
    int z;
    __asm__ ("" : : "m" (clip));
    z = 0;
    if (h->charset == 4)
        FUN_081a2578(h->clip, line, status, FUN_08046bc4, &clip, z, z);
    else if (h->charset == 11)
        FUN_081a2578(h->clip, line, status, 0, &clip, z, z);
    else
        FUN_081a2578(h->clip, line, status, gsm0_To_utf8, &clip, z, z);
    if (clip != 0) {
        if (GPhoneInd_GetValue(h->ind, 0) <= 0)
            GPhoneSrv_SetLine(h->srv, 1, clip->number, clip->type, clip->name);
        GPhoneInd_AtStart(h->ind);
        Timer_Start(h->timer, 10000);
    } else {
        *status = 2;
    }
}
