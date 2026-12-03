/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_param {
    int type;
    int f4;
    int f8;
    char *value;
    int len;
    struct dproto_param *next;
};

struct dproto_params {
    unsigned char f0;
    int encoding;
    int charset;
    unsigned char flag[73];
    char name[32];
    unsigned char other;
};

void *StarRec_PAL_memset(void *p, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08047db4") __attribute__((pure));
char *dproto_ToUpper(char *s, int n) __asm__("FUN_080af064");

extern const char s_7bit[] __asm__("s_082d2c0c");
extern const char s_8bit[] __asm__("s_082d2c14");
extern const char s_qp[] __asm__("s_082d2c1c");
extern const char s_base64[] __asm__("s_082d2c30");
extern const char s_b[] __asm__("s_082d2de4");
extern const char s_utf8[] __asm__("s_082d2bdc");
extern const char s_jis[] __asm__("s_082d2be4");
extern const char s_shiftJis[] __asm__("s_082d2be8");
extern const char s_shiftJis2[] __asm__("s_082d2bf4");
extern const char s_iso2022jp[] __asm__("s_082d2c00");

int dproto_GetParams(struct dproto_param *list, struct dproto_params *out) __asm__("FUN_080afc34");

int dproto_GetParams(struct dproto_param *list, struct dproto_params *out)
{
    int count = 0;
    struct dproto_param *p;

    if (list == 0)
        return -2;
    if (out == 0)
        return -3;
    StarRec_PAL_memset(out, 0, sizeof(*out));
    for (p = list->next; p != 0; p = p->next) {
        count++;
        if (p->len > 0)
            dproto_ToUpper(p->value, p->len);
        switch (p->type) {
        case 0:
            out->f0 = 1;
            break;
        case 1: {
            int n = p->len;
            char *v;

            if (n > 1) {
                v = p->value;
                if (StarRec_PAL_strncmp(v, s_7bit, n) == 0) {
                    out->encoding = 1;
                    out->flag[4] = 1;
                } else if (StarRec_PAL_strncmp(v, s_8bit, n) == 0) {
                    out->encoding = 2;
                    out->flag[5] = 1;
                } else if (StarRec_PAL_strncmp(v, s_qp, n) == 0) {
                    out->encoding = 3;
                    out->flag[6] = 1;
                } else if (StarRec_PAL_strncmp(v, s_base64, n) == 0) {
                    out->encoding = 4;
                    out->flag[7] = 1;
                } else
                    out->encoding = 5;
            } else if (n == 1 && StarRec_PAL_strncmp(p->value, s_b, 1) == 0) {
                out->encoding = 4;
                out->flag[7] = 1;
            } else
                out->encoding = 5;
            break;
        }
        case 2: {
            char *v = p->value;
            int n = p->len;

            if (StarRec_PAL_strncmp(v, s_utf8, n) == 0) {
                out->charset = 1;
                out->flag[0] = 1;
            } else if (StarRec_PAL_strncmp(v, s_jis, n) == 0) {
                out->charset = 2;
                out->flag[1] = 1;
            } else if (StarRec_PAL_strncmp(v, s_shiftJis, n) == 0 || StarRec_PAL_strncmp(v, s_shiftJis2, n) == 0) {
                out->charset = 3;
                out->flag[2] = 1;
            } else if (StarRec_PAL_strncmp(v, s_iso2022jp, n) == 0) {
                out->charset = 4;
                out->flag[3] = 1;
            } else
                out->charset = 5;
            break;
        }
        case 3:
            out->flag[8] = 1;
            break;
        case 4:
            out->flag[9] = 1;
            break;
        case 5:
            out->flag[10] = 1;
            break;
        case 6:
            out->flag[11] = 1;
            break;
        case 15:
            out->flag[0] = 1;
            break;
        case 16:
            out->flag[1] = 1;
            break;
        case 17:
            out->flag[2] = 1;
            break;
        case 18:
            out->flag[3] = 1;
            break;
        case 19:
            out->flag[4] = 1;
            break;
        case 20:
            out->flag[5] = 1;
            break;
        case 21:
            out->flag[6] = 1;
            break;
        case 22:
            out->flag[7] = 1;
            break;
        case 23:
            out->flag[12] = 1;
            break;
        case 24:
            out->flag[13] = 1;
            break;
        case 25:
            out->flag[14] = 1;
            break;
        case 26:
            out->flag[15] = 1;
            break;
        case 27:
            out->flag[16] = 1;
            break;
        case 28:
            out->flag[17] = 1;
            break;
        case 29:
            out->flag[18] = 1;
            break;
        case 30:
            out->flag[19] = 1;
            break;
        case 31:
            out->flag[20] = 1;
            break;
        case 32:
            out->flag[21] = 1;
            break;
        case 33:
            out->flag[22] = 1;
            break;
        case 34:
            out->flag[23] = 1;
            break;
        case 35:
            out->flag[24] = 1;
            break;
        case 36:
            out->flag[25] = 1;
            break;
        case 37:
            out->flag[26] = 1;
            break;
        case 38:
            out->flag[27] = 1;
            break;
        case 39:
            out->flag[28] = 1;
            break;
        case 40:
            out->flag[29] = 1;
            break;
        case 41:
            out->flag[30] = 1;
            break;
        case 42:
            out->flag[31] = 1;
            break;
        case 43:
            out->flag[32] = 1;
            break;
        case 44:
            out->flag[33] = 1;
            break;
        case 45:
            out->flag[34] = 1;
            break;
        case 46:
            out->flag[35] = 1;
            break;
        case 47:
            out->flag[36] = 1;
            break;
        case 48:
            out->flag[37] = 1;
            break;
        case 49:
            out->flag[38] = 1;
            break;
        case 50:
            out->flag[39] = 1;
            break;
        case 51:
            out->flag[40] = 1;
            break;
        case 52:
            out->flag[41] = 1;
            break;
        case 53:
            out->flag[42] = 1;
            break;
        case 54:
            out->flag[43] = 1;
            break;
        case 55:
            out->flag[44] = 1;
            break;
        case 56:
            out->flag[45] = 1;
            break;
        case 57:
            out->flag[46] = 1;
            break;
        case 58:
            out->flag[47] = 1;
            break;
        case 59:
            out->flag[48] = 1;
            break;
        case 60:
            out->flag[49] = 1;
            break;
        case 61:
            out->flag[50] = 1;
            break;
        case 62:
            out->flag[51] = 1;
            break;
        case 63:
            out->flag[58] = 1;
            break;
        case 64:
            out->flag[59] = 1;
            break;
        case 65:
            out->flag[52] = 1;
            break;
        case 66:
            out->flag[53] = 1;
            break;
        case 67:
            out->flag[54] = 1;
            break;
        case 68:
            out->flag[55] = 1;
            break;
        case 69:
            out->flag[56] = 1;
            break;
        case 70:
            out->flag[57] = 1;
            break;
        case 71:
            out->flag[60] = 1;
            break;
        case 72:
            out->flag[61] = 1;
            break;
        case 73:
            out->flag[62] = 1;
            break;
        case 74:
            out->flag[63] = 1;
            break;
        case 75:
            out->flag[64] = 1;
            break;
        case 76:
            out->flag[65] = 1;
            break;
        case 8:
            out->flag[66] = 1;
            break;
        case 9:
            out->flag[67] = 1;
            break;
        case 10:
            out->flag[68] = 1;
            break;
        case 11:
            out->flag[69] = 1;
            break;
        case 12:
            out->flag[70] = 1;
            break;
        case 13:
            out->flag[71] = 1;
            break;
        case 14:
            out->flag[72] = 1;
            break;
        case 7:
        default:
            out->other = 1;
            break;
        }
        if (p->type >= 8 && p->type <= 14 && (unsigned int)p->len < 32)
            StarRec_PAL_strncpy(out->name, p->value, p->len);
    }
    return count;
}
