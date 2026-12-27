/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-builtin-strlen */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 */
#include "CHBString.h"

extern "C" unsigned strlen(const char *text);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *copyBytes(void *destination, const void *source, unsigned size) __asm__("FUN_08defb3c");
CHBString decodeWestern(const char *text, unsigned size) __asm__("FUN_08c7ac6c");

extern const char dbStringFile[] __asm__("s_09409258");
extern int characterSet __asm__("d_09a328e4");

struct CHBStringHeader {
    int m_references;
    int m_4;
    unsigned m_length;
    unsigned m_size;
    char m_16;
    char m_text[1];
};

struct CHBStringText {
    CHBStringHeader *m_header;
};

class CNavDBString {
public:
    enum { UTF8, WESTERN };
    void assign(const char *text, int raw) __asm__("FUN_081b0788");

private:
    CHBString m_text;
    int m_characterSet;
};

void CNavDBString::assign(const char *text, int raw)
{
    if (!text)
        return;
    bool western = 0;
    bool utf8 = 0;
    if (!raw) {
        if ((unsigned char)*text == 2) {
            text++;
            western = 1;
        } else if ((unsigned char)*text == 1) {
            text++;
            utf8 = 1;
        }
    }
    if ((m_characterSet == 1 && !western) || utf8)
        m_text = decodeWestern(text, strlen(text));
    else
        m_text = CHBString(text);
}

void encodeWestern(char *text, unsigned size, const CHBStringText &source, int replacement) __asm__("FUN_081b08b4");

void encodeWestern(char *text, unsigned size, const CHBStringText &source, int replacement)
{
    if ((text != 0 && size != 0) != 0) {
        const CHBStringHeader *header = source.m_header;
        unsigned length = header->m_size + 1;
        if (size < length)
            length = size;
        unsigned last = length - 1;
        const char *from = header->m_text;
        for (unsigned i = 0; i < last; i++) {
            char first = *from++;
            int code = (unsigned char)first;
            int out;
            if (first == (char)0xc2) {
                out = (unsigned char)*from++;
                switch (out) {
                case 164:
                case 166:
                case 168:
                case 180:
                case 184:
                case 188:
                case 189:
                case 190:
                    out = replacement;
                    break;
                }
            } else if (code == 0xc3) {
                out = (unsigned char)(*from++ + 64);
            } else if (code == 0xc5) {
                out = (unsigned char)*from++;
                switch (out) {
                case 0xa0:
                    out = 166;
                    break;
                case 0xa1:
                    out = 168;
                    break;
                case 0xbd:
                    out = 180;
                    break;
                case 0xbe:
                    out = 184;
                    break;
                case 0x92:
                    out = 188;
                    break;
                case 0x93:
                    out = 189;
                    break;
                case 0xb8:
                    out = 190;
                    break;
                default:
                    out = replacement;
                    break;
                }
            } else if (code == 0xe2) {
                out = replacement;
                if ((unsigned char)*from++ == 0x82 && (unsigned char)*from == 0xac)
                    out = 164;
                from++;
            } else if ((signed char)code < 0) {
                int count = 0;
                for (int bit = 0; bit < 7; bit++) {
                    if ((code >> (7 - bit)) & 1)
                        count++;
                    else
                        bit = 8;
                }
                if (count >= 2 && count <= 6) {
                    from += count - 1;
                    out = replacement;
                } else {
                    out = 0;
                }
            } else {
                out = code;
            }
            text[i] = out;
            if (!out)
                i = last;
        }
        text[last] = 0;
    }
}

void copyDBString(char *text, unsigned size, const CHBStringText &source) __asm__("FUN_081b0a40");

void copyDBString(char *text, unsigned size, const CHBStringText &source)
{
    if ((text != 0 && size != 0) != 0) {
        *text = 0;
        if (source.m_header->m_size) {
            if (source.m_header->m_size >= source.m_header->m_length || characterSet == 2) {
                unsigned length = strlen(source.m_header->m_text) + 1;
                if (size < length)
                    length = size;
                copyBytes(text, source.m_header->m_text, length);
                text[length - 1] = 0;
            } else {
                encodeWestern(text, size, source, '?');
            }
            text[size - 1] = 0;
        }
    } else {
        if (!text)
            hbAssertFailed(143, dbStringFile);
        if (!size)
            hbAssertFailed(144, dbStringFile);
    }
}
