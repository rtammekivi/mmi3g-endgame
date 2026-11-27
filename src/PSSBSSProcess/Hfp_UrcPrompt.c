/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("d_08356095+3");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void Hfp_UrcPrompt(struct Hfp *h, char **line, int *status) __asm__("FUN_08170c10");

void Hfp_UrcPrompt(struct Hfp *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
