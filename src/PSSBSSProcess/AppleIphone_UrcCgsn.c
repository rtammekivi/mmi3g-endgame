/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphone {
    char pad0[0x9d4];
    char info[4];
};

extern const char s_08359dbc[] __asm__("s_08359dbc");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void AppleIphone_UrcCgsn(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819d7a8");

void AppleIphone_UrcCgsn(struct AppleIphone *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_08359dbc);
    FUN_081a5e30(h->info, line, status);
}
