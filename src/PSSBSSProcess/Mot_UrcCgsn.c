/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    char pad0[0x7ec];
    char info[4];
};

extern const char s_08358d8c[] __asm__("s_08358d8c");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Mot_UrcCgsn(struct Mot *h, char **line, int *status) __asm__("FUN_08191a3c");

void Mot_UrcCgsn(struct Mot *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_08358d8c);
    FUN_081a5e30(h->info, line, status);
}
