/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0xa18];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void GsmSia_UrcInfo(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817fb44");

void GsmSia_UrcInfo(struct GsmSia *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
