/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define NULL ((void *)0)

struct sjis_pair {
    unsigned short code;
    unsigned short ucs;
};

extern struct sjis_pair sjis_by_code[7912] __asm__("d_083a835c");

int CSet_UTF8_Encode(unsigned int code, char *out);
int ShiftJIS_ToUtf8(const unsigned char *src, unsigned int len, char *dst, unsigned int *size) __asm__("FUN_08105cdc");

int ShiftJIS_ToUtf8(const unsigned char *src, unsigned int len, char *dst, unsigned int *size)
{
    unsigned int pos = 0;
    unsigned int ucs = 0;
    const unsigned char *s;
    const unsigned char *q;
    unsigned int i;
    unsigned char c;
    unsigned int code;
    int found;
    int lo;
    int hi;
    struct sjis_pair *p;
    struct sjis_pair *e;
    char buf[8];
    int k;
    char *d;
    int ret;

    ret = 3;
    if (src != NULL) if (size != NULL) {
        if (dst == NULL)
            *size = 0;
        for (i = 0; i < len; i++) {
            s = src + i;
            q = s + 1;
            c = *s;
            if (c < 0x20) {
                ucs = c;
                found = 1;
            } else if ((unsigned char)(*s - 0x20) < 0x60) {
                ucs = c;
                found = 1;
                if (c == 0x5c)
                    ucs = 0xa5;
                else if (c == 0x7e)
                    ucs = 0x203e;
            } else if ((unsigned char)(*s + 0x5f) < 0x3f) {
                ucs = c + 0xfec0;
                found = 1;
            } else if ((unsigned char)(c + 0x7f) < 0x1f || (unsigned char)(c + 0x20) < 0x1d) {
                code = (unsigned short)((c << 8) + *q);
                switch (c) {
                    case 0x81:
                        lo = 0;
                        hi = 146;
                        break;
                    case 0x82:
                        lo = 152;
                        hi = 296;
                        break;
                    case 0x83:
                        lo = 304;
                        hi = 437;
                        break;
                    case 0x84:
                        lo = 440;
                        hi = 537;
                        break;
                    case 0x87:
                        lo = 544;
                        hi = 626;
                        break;
                    case 0x88:
                        lo = 632;
                        hi = 725;
                        break;
                    case 0x89:
                        lo = 728;
                        hi = 915;
                        break;
                    case 0x8a:
                        lo = 920;
                        hi = 1107;
                        break;
                    case 0x8b:
                        lo = 1112;
                        hi = 1299;
                        break;
                    case 0x8c:
                        lo = 1304;
                        hi = 1491;
                        break;
                    case 0x8d:
                        lo = 1496;
                        hi = 1683;
                        break;
                    case 0x8e:
                        lo = 1688;
                        hi = 1875;
                        break;
                    case 0x8f:
                        lo = 1880;
                        hi = 2067;
                        break;
                    case 0x90:
                        lo = 2072;
                        hi = 2259;
                        break;
                    case 0x91:
                        lo = 2264;
                        hi = 2451;
                        break;
                    case 0x92:
                        lo = 2456;
                        hi = 2643;
                        break;
                    case 0x93:
                        lo = 2648;
                        hi = 2835;
                        break;
                    case 0x94:
                        lo = 2840;
                        hi = 3027;
                        break;
                    case 0x95:
                        lo = 3032;
                        hi = 3219;
                        break;
                    case 0x96:
                        lo = 3224;
                        hi = 3411;
                        break;
                    case 0x97:
                        lo = 3416;
                        hi = 3603;
                        break;
                    case 0x98:
                        lo = 3608;
                        hi = 3752;
                        break;
                    case 0x99:
                        lo = 3760;
                        hi = 3947;
                        break;
                    case 0x9a:
                        lo = 3952;
                        hi = 4139;
                        break;
                    case 0x9b:
                        lo = 4144;
                        hi = 4331;
                        break;
                    case 0x9c:
                        lo = 4336;
                        hi = 4523;
                        break;
                    case 0x9d:
                        lo = 4528;
                        hi = 4715;
                        break;
                    case 0x9e:
                        lo = 4720;
                        hi = 4907;
                        break;
                    case 0x9f:
                        lo = 4912;
                        hi = 5099;
                        break;
                    case 0xe0:
                        lo = 5104;
                        hi = 5291;
                        break;
                    case 0xe1:
                        lo = 5296;
                        hi = 5483;
                        break;
                    case 0xe2:
                        lo = 5488;
                        hi = 5675;
                        break;
                    case 0xe3:
                        lo = 5680;
                        hi = 5867;
                        break;
                    case 0xe4:
                        lo = 5872;
                        hi = 6059;
                        break;
                    case 0xe5:
                        lo = 6064;
                        hi = 6251;
                        break;
                    case 0xe6:
                        lo = 6256;
                        hi = 6443;
                        break;
                    case 0xe7:
                        lo = 6448;
                        hi = 6635;
                        break;
                    case 0xe8:
                        lo = 6640;
                        hi = 6827;
                        break;
                    case 0xe9:
                        lo = 6832;
                        hi = 7019;
                        break;
                    case 0xea:
                        lo = 7024;
                        hi = 7123;
                        break;
                    case 0xed:
                        lo = 7128;
                        hi = 7315;
                        break;
                    case 0xee:
                        lo = 7320;
                        hi = 7505;
                        break;
                    case 0xfa:
                        lo = 7512;
                        hi = 7699;
                        break;
                    case 0xfb:
                        lo = 7704;
                        hi = 7891;
                        break;
                    case 0xfc:
                        lo = 7896;
                        hi = 7907;
                        break;
                    default:
                        lo = 0;
                        hi = 0;
                        break;
                }
                found = 0;
                p = &sjis_by_code[lo];
                e = &sjis_by_code[hi];
                for (; p <= e; p++) {
                    if (p->code == code) {
                        found = 1;
                        ucs = p->ucs;
                        break;
                    }
                }
                if (!found)
                    ucs = 0x20;
                if (*s == 0x81) {
                    if (code == 0x815c)
                        ucs = 0x2014;
                    else if (code == 0x815f)
                        ucs = 0x5c;
                    else if (code == 0x8160)
                        ucs = 0x301c;
                    else if (code == 0x8161)
                        ucs = 0x2016;
                }
                if (i + 1 < len)
                    i++;
            } else {
                return 1;
            }
            if (found == 1) {
                if (CSet_UTF8_Encode(ucs, buf) != 0)
                    return 1;
                if (buf[0] != '\0') {
                    d = (char *)(pos + (unsigned int)dst);
                    k = 0;
                    do {
                        if (dst == NULL) {
                            k++;
                            (*size)++;
                        } else if (pos < *size) {
                            *d++ = buf[k++];
                            pos++;
                        } else {
                            *d = '\0';
                            return 4;
                        }
                    } while (buf[k] != '\0');
                }
            }
        }
        if (dst == NULL) {
            (*size)++;
        } else if (pos < *size) {
            dst[pos] = '\0';
        } else {
            return 4;
        }
        ret = 0;
    }
    return ret;
}
