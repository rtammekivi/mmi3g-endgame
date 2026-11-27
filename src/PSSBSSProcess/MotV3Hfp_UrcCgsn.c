/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    char pad0[0x790];
    char info[4];
};

extern const char s_08358a5c[] __asm__("s_08358a5c");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void MotV3Hfp_UrcCgsn(struct MotV3Hfp *h, char **line, int *status) __asm__("FUN_0818f4f8");

void MotV3Hfp_UrcCgsn(struct MotV3Hfp *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_08358a5c);
    FUN_081a5e30(h->info, line, status);
}
