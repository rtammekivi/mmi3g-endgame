/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("d_08356491+3");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void Hfp10_UrcPrompt(struct Hfp10 *h, char **line, int *status) __asm__("FUN_08173670");

void Hfp10_UrcPrompt(struct Hfp10 *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
