/* asmtree-cflags: -gcc=2.95 -O1 */
extern const unsigned char cp1252_utf8_tab[32][3] __asm__("d_082a18d4");

void u16_to_u32(const unsigned short *src, unsigned *dst, int n) __asm__("FUN_08081960");
int cp1252_to_utf8(const char *src, char *dst, int *len, int max) __asm__("FUN_080819a0");

void u16_to_u32(const unsigned short *src, unsigned *dst, int n)
{
    int i;

    for (i = 0; i < n; i++)
        dst[i] = src[i];
}

int cp1252_to_utf8(const char *src, char *dst, int *len, int max)
{
    int changed = 0;
    int o = 0;
    int i;
    unsigned char b;
    char c;

    for (i = 0; i < *len; i++) {
        if ((unsigned char)(src[i] - 0x80) < 0x20) {
            if (o > max - 4)
                break;
            b = cp1252_utf8_tab[(unsigned char)src[i] - 0x80][0];
            if (b) {
                *dst++ = b;
                o++;
            }
            b = cp1252_utf8_tab[(unsigned char)src[i] - 0x80][1];
            if (b) {
                *dst++ = b;
                o++;
            }
            b = cp1252_utf8_tab[(unsigned char)src[i] - 0x80][2];
            if (b) {
                *dst++ = b;
                o++;
            }
            changed = 1;
        } else if ((c = src[i]) < 0) {
            if (o > max - 3)
                break;
            *dst++ = (((unsigned char)c >> 6) & 3) | 0xc0;
            *dst++ = (src[i] & 0x3f) | 0x80;
            changed = 1;
            o += 2;
            (*len)++;
        } else {
            if (o > max - 2)
                break;
            *dst++ = src[i];
            o++;
        }
    }
    *dst = 0;
    *len = o;
    return changed;
}
