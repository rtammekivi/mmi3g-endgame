/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("d_083592c1+3");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void MotHfp15_UrcPrompt(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_08195a40");

void MotHfp15_UrcPrompt(struct MotHfp15 *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
