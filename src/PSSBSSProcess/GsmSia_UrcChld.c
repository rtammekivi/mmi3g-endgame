/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x94];
    char flags[4];
};

int GPhoneFlags_ParseCHLD(void *s, char **p, int *status) __asm__("FUN_081675a4");

void GsmSia_UrcChld(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817ebe8");

void GsmSia_UrcChld(struct GsmSia *h, char **line, int *status)
{
    GPhoneFlags_ParseCHLD(h->flags, line, status);
}
