/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
};

extern const char s_esc[] __asm__("d_08357689+3");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void GsmSia_UrcPrompt(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fb60");

void GsmSia_UrcPrompt(struct GsmSia *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->ch);
}
