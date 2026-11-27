/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x9e4];
    char info[4];
};

extern const char s_0835919c[] __asm__("s_0835919c");

int GPhoneParse_Literal(char **p, int *status, const char *s) __asm__("FUN_081639d8");
int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void MotHfp15_UrcCgsn(struct MotHfp15 *h, char **line, int *status) __asm__("FUN_08194930");

void MotHfp15_UrcCgsn(struct MotHfp15 *h, char **line, int *status)
{
    GPhoneParse_Literal(line, status, s_0835919c);
    FUN_081a5e30(h->info, line, status);
}
