/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x9d4];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void AppleIphone_UrcInfo(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819e734");

void AppleIphone_UrcInfo(struct AppleIphone *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
