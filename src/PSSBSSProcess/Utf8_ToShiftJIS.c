/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#define NULL ((void *)0)

struct sjis_pair {
    unsigned short code;
    unsigned short ucs;
};

extern struct sjis_pair sjis_by_ucs[7728] __asm__("d_083a0a9c");

int CSet_UTF8_Decode(const char **pos, unsigned int *code);
int StarRec_UTF8_strlen(const char *text);
int Utf8_ToShiftJIS(const char *src, char *dst, unsigned int *size, char repl) __asm__("FUN_081061e8");

int Utf8_ToShiftJIS(const char *src, char *dst, unsigned int *size, char repl)
{
    char *d = dst;
    unsigned int code;
    unsigned int pos = 0;
    const char *s = src;
    unsigned int count;
    unsigned int n = 0;
    int hi = 0;
    int found = 0;
    unsigned short sjis = 0;
    int lo = 0;
    int ret = 3;
    unsigned char h;
    struct sjis_pair *p;
    struct sjis_pair *e;

    if (src != NULL) if (size != NULL) {
        if (d == NULL)
            *size = 0;
        count = StarRec_UTF8_strlen(src);
        while (n < count) {
            if (CSet_UTF8_Decode(&s, &code) != 0)
                return 1;
            n++;
            h = code >> 8;
            if (code < 0x80) {
                sjis = code;
            } else if (code - 0xff61 < 0x3f) {
                sjis = code - 0xfec0;
            } else {
                if (h <= 0x20) {
                    lo = 0;
                    hi = 135;
                } else if (h >= 0x26 && h <= 0x32) {
                    lo = 299;
                    hi = 514;
                } else if (h > 0xfa) {
                    lo = 7619;
                    hi = 7723;
                } else if (h >= 0x21 && h <= 0x25) {
                    lo = 136;
                    hi = 298;
                } else if (h >= 0x33 && h <= 0x4e) {
                    lo = 515;
                    hi = 663;
                } else if (h >= 0x4f && h <= 0x50) {
                    lo = 664;
                    hi = 872;
                } else if (h >= 0x51 && h <= 0x52) {
                    lo = 873;
                    hi = 1114;
                } else if (h >= 0x53 && h <= 0x54) {
                    lo = 1115;
                    hi = 1339;
                } else if (h >= 0x55 && h <= 0x57) {
                    lo = 1340;
                    hi = 1545;
                } else if (h >= 0x58 && h <= 0x5a) {
                    lo = 1546;
                    hi = 1780;
                } else if (h >= 0x5b && h <= 0x5c) {
                    lo = 1781;
                    hi = 1988;
                } else if (h >= 0x5d && h <= 0x5e) {
                    lo = 1989;
                    hi = 2170;
                } else if (h >= 0x5f && h <= 0x60) {
                    lo = 2171;
                    hi = 2404;
                } else if (h >= 0x61 && h <= 0x62) {
                    lo = 2405;
                    hi = 2625;
                } else if (h >= 0x63 && h <= 0x65) {
                    lo = 2626;
                    hi = 2876;
                } else if (h >= 0x66 && h <= 0x67) {
                    lo = 2877;
                    hi = 3124;
                } else if (h >= 0x68 && h <= 0x69) {
                    lo = 3125;
                    hi = 3324;
                } else if (h >= 0x6a && h <= 0x6c) {
                    lo = 3325;
                    hi = 3586;
                } else if (h >= 0x6d && h <= 0x6f) {
                    lo = 3587;
                    hi = 3854;
                } else if (h >= 0x70 && h <= 0x73) {
                    lo = 3855;
                    hi = 4139;
                } else if (h >= 0x74 && h <= 0x75) {
                    lo = 4140;
                    hi = 4325;
                } else if (h >= 0x76 && h <= 0x77) {
                    lo = 4326;
                    hi = 4485;
                } else if (h >= 0x78 && h <= 0x7a) {
                    lo = 4486;
                    hi = 4729;
                } else if (h >= 0x7b && h <= 0x7d) {
                    lo = 4730;
                    hi = 5016;
                } else if (h >= 0x7e && h <= 0x81) {
                    lo = 5017;
                    hi = 5329;
                } else if (h >= 0x82 && h <= 0x83) {
                    lo = 5330;
                    hi = 5505;
                } else if (h >= 0x84 && h <= 0x86) {
                    lo = 5506;
                    hi = 5728;
                } else if (h >= 0x87 && h <= 0x8a) {
                    lo = 5729;
                    hi = 6069;
                } else if (h >= 0x8b && h <= 0x8e) {
                    lo = 6070;
                    hi = 6338;
                } else if (h >= 0x8f && h <= 0x91) {
                    lo = 6339;
                    hi = 6615;
                } else if (h >= 0x92 && h <= 0x95) {
                    lo = 6616;
                    hi = 6877;
                } else if (h >= 0x96 && h <= 0x98) {
                    lo = 6878;
                    hi = 7140;
                } else if (h >= 0x99 && h <= 0x9c) {
                    lo = 7141;
                    hi = 7389;
                } else if (h >= 0x9d && h <= 0xfa) {
                    lo = 7390;
                    hi = 7618;
                }
                p = &sjis_by_ucs[lo];
                e = &sjis_by_ucs[hi];
                for (; p <= e; p++) {
                    if (code == p->ucs) {
                        sjis = p->code;
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    sjis = repl;
            }
            if (sjis < 0x80 || (unsigned short)(sjis - 0xa1) < 0x3f) {
                if (d == NULL) {
                    (*size)++;
                } else if (pos < *size) {
                    *d = sjis;
                    pos++;
                    d++;
                } else {
                    return 4;
                }
            } else {
                if (d == NULL) {
                    (*size)++;
                } else if (pos < *size) {
                    *d = sjis >> 8;
                    d++;
                    *d = sjis;
                    pos += 2;
                    d++;
                } else {
                    return 4;
                }
            }
        }
        if (d == NULL) {
            (*size)++;
        } else if (pos < *size) {
            *d = '\0';
        } else {
            return 4;
        }
        ret = 0;
    }
    return ret;
}
