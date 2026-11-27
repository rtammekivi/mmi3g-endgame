/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("s_08358a6c+12");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void MotV3Hfp_UrcPrompt(struct MotV3Hfp *h, char **line, int *status) __asm__("FUN_0818fd28");

void MotV3Hfp_UrcPrompt(struct MotV3Hfp *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
