/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x98];
    int charset;
    char pad9c[0x564 - 0x9c];
    char timer[0x5b0 - 0x564];
    char clip[4];
};

void FUN_081a2578(void *c, char **p, int *status, int (*conv)(), void **clip, int a, int b) __asm__("FUN_081a2578");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");

void AppleIphone_UrcClip(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819dbdc");

void AppleIphone_UrcClip(struct AppleIphone *h, char **line, int *status)
{
    void *clip = 0;

    if (h->charset == 4)
        FUN_081a2578(h->clip, line, status, FUN_08046bc4, &clip, 0, 0);
    else if (h->charset == 11)
        FUN_081a2578(h->clip, line, status, 0, &clip, 0, 0);
    else
        FUN_081a2578(h->clip, line, status, gsm0_To_utf8, &clip, 0, 0);
    if (clip != 0)
        FUN_081a240c(h->timer);
    else
        *status = 2;
}
