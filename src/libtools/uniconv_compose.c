typedef struct NormRec {
    unsigned int code;
    unsigned short compat;
    unsigned char flags;
    unsigned char klass;
    unsigned short decomp;
    unsigned short first;
    unsigned short second;
    unsigned short pad;
} NormRec;

extern const unsigned short norm_top[] __asm__("d_00076e2a") __attribute__((visibility("hidden")));
extern const unsigned short *const norm_trie[] __asm__("d_0007f054") __attribute__((visibility("hidden")));
extern const NormRec norm_recs[] __asm__("d_0003eb70") __attribute__((visibility("hidden")));
extern const unsigned short norm_decomp[] __asm__("d_0006146c") __attribute__((visibility("hidden")));
extern const unsigned char norm_pairs[] __asm__("d_0005c91c") __attribute__((visibility("hidden")));
extern const unsigned short norm_blocks[] __asm__("d_0005bfb0") __attribute__((visibility("hidden")));

static inline unsigned short norm_find(unsigned int c)
{
    unsigned short k = norm_top[c >> 21];

    k = norm_trie[k][(c & 0x1fffff) >> 13];
    k = norm_trie[k][(c & 0x1fff) >> 6];
    k = norm_trie[k][(c & 0x3f) >> 3];
    return norm_trie[k][c & 7];
}

static inline int from_utf8(unsigned int c)
{
    return (c & 0x3f) | (c >> 2 & 0xfc0) | (c >> 4 & 0xf000);
}

static inline unsigned int to_utf8_e1(unsigned int c)
{
    return (c & 0x3f) | (c << 2 & 0x3f00) | 0xe18080;
}

int UniConv_Normalization_First(const unsigned char *s, unsigned int *codes, unsigned short *keys, int *n, int compat)
{
    int count = 0;
    unsigned int c;
    unsigned short key;
    int k;

    if (s == 0 || codes == 0 || keys == 0 || n == 0 || *n <= 0)
        return 0x501;
    if (*s == 0) {
        *n = count;
        return 0;
    }
    while (*s != 0) {
        switch (*s >> 4) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            c = *s++;
            break;
        case 12:
        case 13:
            c = (s[0] << 8) + s[1];
            s += 2;
            break;
        case 14:
            c = (s[0] << 16) + (s[1] << 8) + s[2];
            s += 3;
            break;
        case 15:
            c = (s[0] << 24) + (s[1] << 16) + (s[2] << 8) + s[3];
            s += 4;
            break;
        default:
            return 0x583;
        }
        key = norm_find(c);
        if (norm_recs[key].flags & 8) {
            if (norm_recs[key].flags & 16) {
                int h;
                int l;
                int v;
                int t;
                unsigned short kt;
                unsigned short kv;
                unsigned short kl;

                if (norm_recs[key].flags & 32)
                    return 0x583;
                h = from_utf8(c) - 0xac00;
                l = h / 588 + 0x1100;
                v = h % 588 / 28 + 0x1161;
                t = h % 28 + 0x11a7;
                c = to_utf8_e1(l);
                kl = norm_find(c);
                if (count >= *n)
                    return 0x581;
                keys[count] = kl;
                codes[count++] = c;
                c = to_utf8_e1(v);
                kv = norm_find(c);
                if (count >= *n)
                    return 0x581;
                keys[count] = kv;
                codes[count++] = c;
                if (t != 0x11a7) {
                    c = to_utf8_e1(t);
                    kt = norm_find(c);
                    if (count >= *n)
                        return 0x581;
                    keys[count] = kt;
                    codes[count++] = c;
                }
            } else {
                unsigned short p = norm_recs[key].decomp;
                int len = norm_decomp[p++];

                for (k = 0; k < len; k++) {
                    unsigned short kd = norm_decomp[p++];

                    if (count >= *n)
                        return 0x581;
                    keys[count] = kd;
                    codes[count++] = norm_recs[kd].code;
                }
            }
        } else {
            if (count >= *n)
                return 0x581;
            keys[count] = key;
            codes[count++] = c;
        }
    }
    if (compat != 0) {
        for (k = 0; k < count; k++) {
            unsigned short v = norm_recs[keys[k]].compat;

            if (v != 0xffff) {
                keys[k] = v;
                codes[k] = norm_recs[v].code;
            }
        }
    }
    for (k = 0; k < count - 1; k++) {
        unsigned short a, b;
        int kb;

        a = keys[k];
        b = keys[k + 1];
        kb = norm_recs[b].klass;
        if (kb != 0 && norm_recs[a].klass > kb) {
            unsigned int t;

            t = codes[k];
            codes[k] = codes[k + 1];
            codes[k + 1] = t;
            keys[k] = b;
            keys[k + 1] = a;
            k--;
            if (k != -1)
                k--;
        }
    }
    {
        int i;
        int last;
        int start;

        for (i = 1, last = 0, start = 0; i < count; i++) {
            unsigned int m = norm_recs[keys[start]].first + norm_recs[keys[i]].second * 357;
            unsigned short pair = norm_pairs[m];

            if (pair == 255) {
                if (codes[last] - 0xe18480 <= 18 && codes[i] - 0xe185a1 <= 20) {
                    int l = from_utf8(codes[last]) - 0x1100;
                    int v = from_utf8(codes[i]) - 0x1161;
                    int t = 0;
                    int h;

                    i++;
                    if (i < count && codes[i] - 0xe186a7 <= 219) {
                        t = from_utf8(codes[i]) - 0x11a7;
                        i++;
                    }
                    h = (l * 21 + v) * 28 + t + 0xac00;
                    codes[last] = (h & 0x3f) | (h << 2 & 0x3f00) | (h >> 12 & 15) << 16 | 0xe08080;
                    keys[last] = 3130;
                    if (i >= count)
                        break;
                }
                last++;
                keys[last] = keys[i];
                codes[last] = codes[i];
                if (norm_recs[keys[i]].klass == 0)
                    start = last;
            } else {
                int kc = norm_recs[keys[i]].klass;

                if (last == start || norm_recs[keys[last]].klass < kc) {
                    keys[start] = norm_blocks[m >> 4] + pair;
                    codes[start] = norm_recs[keys[start]].code;
                } else {
                    last++;
                    keys[last] = keys[i];
                    codes[last] = codes[i];
                    if (kc == 0)
                        start = last;
                }
            }
        }
        *n = last + 1;
    }
    return 0;
}
