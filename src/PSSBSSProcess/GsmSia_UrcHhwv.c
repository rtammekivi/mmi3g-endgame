/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0xc74];
    int hwVersion;
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");

void GsmSia_UrcHhwv(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fb9c");

void GsmSia_UrcHhwv(struct GsmSia *h, char **line, int *status)
{
    int v = 0;

    GPhoneParse_UInt(line, status, &v, 0);
    h->hwVersion = v;
}
