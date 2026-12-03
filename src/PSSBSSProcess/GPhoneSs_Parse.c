/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSsCode {
    int code;
    int mode;
};

extern const char s_sa[] __asm__("s_0835a948+8");
extern const char s_ss[] __asm__("s_0835a948+12");
extern const char s_aa[] __asm__("s_0835a948+16");
extern const char s_s[] __asm__("s_0835a948+20");
extern const char s_a[] __asm__("s_0835a948+24");
extern const char s_002a[] __asm__("s_0835a964");
extern const char s_002s[] __asm__("s_0835a96c");
extern const char s_0003a[] __asm__("s_0835a974");
extern const char s_0003s[] __asm__("s_0835a97c");
extern const char s_03a[] __asm__("s_0835a97c+8");
extern const char s_03s[] __asm__("s_0835a97c+12");
extern const char s_004a[] __asm__("s_0835a98c");
extern const char s_004s[] __asm__("s_0835a994");
extern const char s_042a[] __asm__("s_0835a99c");
extern const char s_042s[] __asm__("s_0835a9a4");
extern const char s_04a[] __asm__("s_0835a9a4+8");
extern const char s_04s[] __asm__("s_0835a9a4+12");
extern const char s_052a[] __asm__("s_0835a9b4");
extern const char s_052s[] __asm__("s_0835a9bc");
extern const char s_05a[] __asm__("s_0835a9bc+8");
extern const char s_05s[] __asm__("s_0835a9bc+12");
extern const char s_imei[] __asm__("s_0835a9cc");
extern const char s_imeis[] __asm__("s_0835a9d4");
extern const char s_21a[] __asm__("s_0835a9d4+8");
extern const char s_21s[] __asm__("s_0835a9d4+12");
extern const char s_q30[] __asm__("s_0835a9e4");
extern const char s_q31[] __asm__("s_0835a9ec");
extern const char s_d31[] __asm__("s_0835a938");
extern const char s_e31[] __asm__("s_0835a930");
extern const char s_330a[] __asm__("s_0835a9f4");
extern const char s_330s[] __asm__("s_0835a9fc");
extern const char s_331a[] __asm__("s_0835aa04");
extern const char s_331s[] __asm__("s_0835aa0c");
extern const char s_332a[] __asm__("s_0835aa14");
extern const char s_332s[] __asm__("s_0835aa1c");
extern const char s_333a[] __asm__("s_0835aa24");
extern const char s_333s[] __asm__("s_0835aa2c");
extern const char s_33a[] __asm__("s_0835aa2c+8");
extern const char s_33s[] __asm__("s_0835aa2c+12");
extern const char s_351a[] __asm__("s_0835aa3c");
extern const char s_351s[] __asm__("s_0835aa44");
extern const char s_353a[] __asm__("s_0835aa4c");
extern const char s_353s[] __asm__("s_0835aa54");
extern const char s_35a[] __asm__("s_0835aa54+8");
extern const char s_35s[] __asm__("s_0835aa54+12");
extern const char s_q43[] __asm__("s_0835aa64");
extern const char s_d43[] __asm__("s_0835aa6c");
extern const char s_e43[] __asm__("s_0835aa74");
extern const char s_61a[] __asm__("s_0835aa74+8");
extern const char s_61s[] __asm__("s_0835aa74+12");
extern const char s_62a[] __asm__("s_0835aa74+16");
extern const char s_62s[] __asm__("s_0835aa74+20");
extern const char s_67a[] __asm__("s_0835aa74+24");
extern const char s_67s[] __asm__("s_0835aa74+28");
extern const char s_q76[] __asm__("s_0835aa94");
extern const char s_q77[] __asm__("s_0835aa9c");
extern const char s_e98[] __asm__("s_0835aaa4");
extern const char s_e99[] __asm__("s_0835aaac");

int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

void GPhoneSs_Parse(const char *s, struct GPhoneSsCode *o) __asm__("FUN_081a51f8");

void GPhoneSs_Parse(const char *s, struct GPhoneSsCode *o)
{
    int n = 0;

    o->code = 1;
    if (StarRec_PAL_strncmp(s_sa, s, 2) == 0) {
        o->mode = 2;
        n = 2;
    } else if (StarRec_PAL_strncmp(s_ss, s, 2) == 0) {
        o->mode = 3;
        n = 2;
    } else if (StarRec_PAL_strncmp(s_aa, s, 2) == 0) {
        o->mode = 4;
        n = 2;
    } else if (StarRec_PAL_strncmp(s_s, s, 1) == 0) {
        o->mode = 1;
        n = 1;
    } else if (StarRec_PAL_strncmp(s_a, s, 1) == 0) {
        o->mode = 0;
        n = 1;
    }
    if (StarRec_PAL_strncmp(s_002a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_002s, s + n, 4) == 0)
        o->code = 18;
    else if (StarRec_PAL_strncmp(s_0003a, s + n, 5) == 0 || StarRec_PAL_strncmp(s_0003s, s + n, 5) == 0)
        o->code = 7;
    else if (StarRec_PAL_strncmp(s_03a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_03s, s + n, 3) == 0)
        o->code = 8;
    else if (StarRec_PAL_strncmp(s_004a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_004s, s + n, 4) == 0)
        o->code = 19;
    else if (StarRec_PAL_strncmp(s_042a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_042s, s + n, 4) == 0)
        o->code = 4;
    else if (StarRec_PAL_strncmp(s_04a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_04s, s + n, 3) == 0)
        o->code = 3;
    else if (StarRec_PAL_strncmp(s_052a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_052s, s + n, 4) == 0)
        o->code = 6;
    else if (StarRec_PAL_strncmp(s_05a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_05s, s + n, 3) == 0)
        o->code = 5;
    else if (StarRec_PAL_strcmp(s_imei, s) == 0)
        o->code = 2;
    else if (StarRec_PAL_strncmp(s_imeis, s, 5) == 0)
        o->code = 28;
    else if (StarRec_PAL_strncmp(s_21a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_21s, s + n, 3) == 0)
        o->code = 14;
    else if (StarRec_PAL_strcmp(s_q30, s) == 0)
        o->code = 9;
    else if (StarRec_PAL_strcmp(s_q31, s) == 0)
        o->code = 10;
    else if (StarRec_PAL_strcmp(s_d31, s) == 0) {
        o->code = 10;
        o->mode = 6;
    } else if (StarRec_PAL_strcmp(s_e31, s) == 0) {
        o->code = 10;
        o->mode = 5;
    } else if (StarRec_PAL_strncmp(s_330a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_330s, s + n, 4) == 0)
        o->code = 25;
    else if (StarRec_PAL_strncmp(s_331a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_331s, s + n, 4) == 0)
        o->code = 21;
    else if (StarRec_PAL_strncmp(s_332a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_332s, s + n, 4) == 0)
        o->code = 22;
    else if (StarRec_PAL_strncmp(s_333a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_333s, s + n, 4) == 0)
        o->code = 26;
    else if (StarRec_PAL_strncmp(s_33a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_33s, s + n, 3) == 0)
        o->code = 20;
    else if (StarRec_PAL_strncmp(s_351a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_351s, s + n, 4) == 0)
        o->code = 24;
    else if (StarRec_PAL_strncmp(s_353a, s + n, 4) == 0 || StarRec_PAL_strncmp(s_353s, s + n, 4) == 0)
        o->code = 27;
    else if (StarRec_PAL_strncmp(s_35a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_35s, s + n, 3) == 0)
        o->code = 23;
    else if (StarRec_PAL_strcmp(s_q43, s) == 0)
        o->code = 11;
    else if (StarRec_PAL_strcmp(s_d43, s) == 0)
        o->code = 11;
    else if (StarRec_PAL_strcmp(s_e43, s) == 0)
        o->code = 11;
    else if (StarRec_PAL_strncmp(s_61a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_61s, s + n, 3) == 0)
        o->code = 16;
    else if (StarRec_PAL_strncmp(s_62a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_62s, s + n, 3) == 0)
        o->code = 17;
    else if (StarRec_PAL_strncmp(s_67a, s + n, 3) == 0 || StarRec_PAL_strncmp(s_67s, s + n, 3) == 0)
        o->code = 15;
    else if (StarRec_PAL_strcmp(s_q76, s) == 0)
        o->code = 12;
    else if (StarRec_PAL_strcmp(s_q77, s) == 0)
        o->code = 13;
    else if (StarRec_PAL_strcmp(s_e98, s) == 0 || StarRec_PAL_strcmp(s_e99, s) == 0)
        o->code = 0;
}
