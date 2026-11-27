/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x98];
    int charset;
    char pad9c[0x324 - 0x9c];
    char ringTimer[0x574 - 0x324];
    char timer[0x71c - 0x574];
    char ccwa[4];
};

void FUN_081a28c0(void *c, char **p, int *status, int (*conv)(), void **ccwa, int a, int b) __asm__("FUN_081a28c0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int gsm0_To_utf8() __asm__("FUN_08046e9c");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");

void MotHfp15_UrcCcwa(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_08194888");

void MotHfp15_UrcCcwa(struct MotHfp15 *h, char **line, int *status)
{
    void *ccwa = 0;

    if (h->charset == 4)
        FUN_081a28c0(h->ccwa, line, status, FUN_08046bc4, &ccwa, 0, 0);
    else if (h->charset == 11)
        FUN_081a28c0(h->ccwa, line, status, 0, &ccwa, 0, 0);
    else
        FUN_081a28c0(h->ccwa, line, status, gsm0_To_utf8, &ccwa, 0, 0);
    if (ccwa != 0) {
        FUN_081a240c(h->timer);
        Timer_Start(h->ringTimer, 35000);
    } else
        *status = 2;
}
