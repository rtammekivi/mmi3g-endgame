/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x9d8];
    char info[4];
};

extern const char s_083595e4[] __asm__("s_083595e4");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Hfp10Clcc_UrcCgsn(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_08197d70");

void Hfp10Clcc_UrcCgsn(struct Hfp10Clcc *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_083595e4);
    FUN_081a5e30(h->info, line, status);
}
