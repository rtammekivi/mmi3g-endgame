/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int hbWideLength(const unsigned short *text) __asm__("FUN_08084e56");
unsigned hbTextLength(const char *text) __asm__("FUN_0805efc0");
extern const char sCHBUTF8ConverterCpp[] __asm__("s_093d6598");
extern const char emptyText[] __asm__("d_09a31874");

class CHBUTF8Converter {
public:
    const char *convert(const unsigned short *text, unsigned *size) __asm__("FUN_08084eb8");

private:
    void allocate(int size) __asm__("FUN_08084e80");

    char *m_text;
};

const char *CHBUTF8Converter::convert(const unsigned short *text, unsigned *size)
{
    const char *result = emptyText;
    int bytes = hbWideLength(text) * 2;
    *size = 1;
    if ((bytes == 0 || text == 0) != 0)
        return result;
    const unsigned short *from = text;
    int length = 0;
    unsigned c;
    while ((c = *text) != 0) {
        if (c > 127) {
            if (c > 0x7ff)
                length += 3;
            else
                length += 2;
        } else {
            length++;
        }
        text++;
    }
    allocate(length + 1);
    if (!m_text)
        hbAssertFailed(122, sCHBUTF8ConverterCpp);
    if (m_text) {
        char *to = m_text;
        while ((c = *from) != 0) {
            if (c <= 127) {
                *to++ = c;
            } else if (c <= 0x7ff) {
                *to++ = (c >> 6) + 0xc0;
                *to++ = (c & 63) + 0x80;
            } else {
                *to++ = (c >> 12) + 0xe0;
                *to++ = ((c >> 6) & 63) + 0x80;
                *to++ = (c & 63) + 0x80;
            }
            from++;
        }
        m_text[length] = 0;
        result = m_text;
        *size = hbTextLength(result) + 1;
    }
    return result;
}
