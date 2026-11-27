/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("d_08359ed0");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void AppleIphone_UrcPrompt(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e750");

void AppleIphone_UrcPrompt(struct AppleIphone *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
