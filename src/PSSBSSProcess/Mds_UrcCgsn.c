/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0xb68];
    char info[4];
};

extern const char s_08356f40[] __asm__("s_08356f40");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Mds_UrcCgsn(struct Mds *h, char **line, int *status) __asm__("FUN_0817a9f8");

void Mds_UrcCgsn(struct Mds *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_08356f40);
    FUN_081a5e30(h->info, line, status);
}
