/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv {
    char pad0[0x4108];
    int simType;
    char imsi[0x84];
};

char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int GPhoneSrv_SetSimType(struct GPhoneSrv *s, int type) __asm__("FUN_0815c8e4");

extern const char s_imsi0[] __asm__("s_08350d20");
extern const char s_imsi1[] __asm__("s_08350d30");
extern const char s_imsi2[] __asm__("s_08350d40");
extern const char s_imsi3[] __asm__("s_08350d50");
extern const char s_imsi4[] __asm__("s_08350d60");
extern const char s_imsi5[] __asm__("s_08350d70");
extern const char s_imsi6[] __asm__("s_08350d80");

int GPhoneSrv_DetectSimType(struct GPhoneSrv *s) __asm__("FUN_0815c904");

int GPhoneSrv_DetectSimType(struct GPhoneSrv *s)
{
    if (s == 0)
        return -9999;
    if (StarRec_PAL_strstr(s->imsi, s_imsi0) || StarRec_PAL_strstr(s->imsi, s_imsi1)
        || StarRec_PAL_strstr(s->imsi, s_imsi2) || StarRec_PAL_strstr(s->imsi, s_imsi3))
        GPhoneSrv_SetSimType(s, 4);
    else if (StarRec_PAL_strstr(s->imsi, s_imsi4))
        GPhoneSrv_SetSimType(s, 3);
    else if (StarRec_PAL_strstr(s->imsi, s_imsi5) || StarRec_PAL_strstr(s->imsi, s_imsi6))
        GPhoneSrv_SetSimType(s, 1);
    return s->simType;
}
