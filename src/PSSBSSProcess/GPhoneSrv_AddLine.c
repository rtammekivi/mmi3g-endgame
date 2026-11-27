/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvLine {
    int used;
    int id;
    char text[0xa1];
    char padA9[0xac - 0xa9];
    int state;
    char flag;
    char padB1[0x16c - 0xb1];
};

struct GPhoneSrv {
    char pad0[0x3684];
    struct GPhoneSrvLine lines[7];
};

char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GPhoneSrv_SyncLines(struct GPhoneSrv *d) __asm__("FUN_0815bbd8");

int GPhoneSrv_AddLine(struct GPhoneSrv *d, const char *text, int *out) __asm__("FUN_0815c1c0");

int GPhoneSrv_AddLine(struct GPhoneSrv *d, const char *text, int *out)
{
    int i;

    if (d == 0)
        return -9999;
    for (i = 0; i < 7; i++) {
        if (d->lines[i].used == 0) {
            d->lines[i].used = 1;
            if (text != 0) {
                StarRec_PAL_strncpy(d->lines[i].text, text, 160);
                d->lines[i].text[160] = 0;
            } else
                d->lines[i].text[0] = 0;
            d->lines[i].flag = 0;
            d->lines[i].state = 0;
            GPhoneSrv_SyncLines(d);
            if (out != 0)
                *out = i + 1;
            break;
        }
    }
    if (i > 6) {
        if (out != 0)
            *out = 0;
    }
    return 0;
}
