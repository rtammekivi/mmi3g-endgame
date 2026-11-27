/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x94];
    unsigned char flags[0x52c - 0x94];
    char timer[0x6d4 - 0x52c];
    char ccwa[4];
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
void FUN_081a28c0(void *c, char **p, int *status, int (*conv)(), void **ccwa, int a, int b) __asm__("FUN_081a28c0");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_08046bc4() __asm__("FUN_08046bc4");
int FUN_08046e9c() __asm__("FUN_08046e9c");

void GsmSia_UrcCcwa(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817ead8");

void GsmSia_UrcCcwa(struct GsmSia *h, char **line, int *status)
{
    void *ccwa = 0;

    if (GPhoneFlags_TestBit(h->flags, 25) != 0)
        FUN_081a28c0(h->ccwa, line, status, FUN_08046bc4, &ccwa, 0, 0);
    else if (GPhoneFlags_TestBit(h->flags, 26) != 0)
        FUN_081a28c0(h->ccwa, line, status, 0, &ccwa, 0, 0);
    else
        FUN_081a28c0(h->ccwa, line, status, FUN_08046e9c, &ccwa, 0, 0);
    if (ccwa != 0)
        FUN_081a240c(h->timer);
    else
        *status = 2;
}
