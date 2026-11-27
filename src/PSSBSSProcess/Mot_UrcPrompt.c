/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    int len;
};

extern char s_esc[] __asm__("s_08358e40+12");

int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void Mot_UrcPrompt(struct Mot *h, char **line, int *status) __asm__("FUN_08192588");

void Mot_UrcPrompt(struct Mot *h, char **line, int *status)
{
    GPhoneSrv_Write(h->srv, s_esc, h->len);
}
