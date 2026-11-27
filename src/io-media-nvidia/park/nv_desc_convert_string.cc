/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

struct NvDescString {
    char *s;
    void assign(const char *c) __asm__("FUN_080b72e0");
};

int fu_str_convert(unsigned charset, unsigned char *src, unsigned len, NvDescString *out) __asm__("FUN_08231280");

struct CNvDescriptorParser {
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ConvertString(NvDescString *s, unsigned len, unsigned char *src)
{
    char buf[256];
    unsigned c = *src;

    if (c <= 31) {
        if (c <= 10 && c != 8)
            return fu_str_convert(c + 4, src, len, s);
        return (int)0x8000000a;
    }
    memcpy(buf, src, len);
    buf[len] = 0;
    s->assign(buf);
    return 0;
}
