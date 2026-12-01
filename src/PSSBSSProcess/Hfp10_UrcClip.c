/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct HfpClip {
    char number[0xa4];
    unsigned int type;
    char name[4];
};

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xa0 - 0x8];
    int charset;
    char pada4[0x350 - 0xa4];
    int waiting;
    char timer[0x418 - 0x354];
    char ind[0x53c - 0x418];
    char clip[4];
};

extern const char hfp10_empty[] __asm__("d_083561fa+2");

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int FUN_08046bc4(char *in, int len, char *out, int max) __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), struct HfpClip **clip, int a, int b) __asm__("FUN_081a2578");
int GPhoneInd_GetValue(void *ind, unsigned int n) __asm__("FUN_08167ae4");
int Ucs2Hex_IsAsciiHex(const char *s) __asm__("FUN_08163fa0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int GPhoneSrv_SetLine(struct GPhoneSrv *d, int idx, const char *number, unsigned int type, const char *name) __asm__("FUN_0815c270");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void Hfp10_UrcClip(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08172740");

void Hfp10_UrcClip(struct Hfp10 *h, char **line, int *status)
{
    char buf[0xa1];
    struct HfpClip *clip;

    clip = 0;
    buf[0] = hfp10_empty[0];
    memset(buf + 1, 0, sizeof(buf) - 1);
    {
        register int z __asm__ ("r2") = 0;
        if (h->charset == 4)
            FUN_081a2578(h->clip, line, status, (int (*)())FUN_08046bc4, &clip, z, z);
        else if (h->charset == 11)
            FUN_081a2578(h->clip, line, status, 0, &clip, z, z);
        else
            FUN_081a2578(h->clip, line, status, gsm0_To_utf8, &clip, z, z);
    }
    if (clip != 0) {
        if (h->charset == 4 && Ucs2Hex_IsAsciiHex(clip->number) != 0
            && FUN_08046bc4(clip->number, -1, buf, 0xa1) == 0)
            StarRec_PAL_strcpy(clip->number, buf);
        if (GPhoneInd_GetValue(h->ind, 0) <= 0)
            GPhoneSrv_SetLine(h->srv, 1, clip->number, clip->type, clip->name);
        GPhoneInd_AtStart(h->ind);
        Timer_Start(h->timer, 10000);
    } else
        *status = 2;
}
