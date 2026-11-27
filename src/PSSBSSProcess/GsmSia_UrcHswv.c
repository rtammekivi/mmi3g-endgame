/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0xc78];
    char swVersion[20];
};

int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");

void GsmSia_UrcHswv(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fbd0");

void GsmSia_UrcHswv(struct GsmSia *h, char **line, int *status)
{
    GPhoneParse_QuotedString(line, status, h->swVersion, 20, 0);
}
