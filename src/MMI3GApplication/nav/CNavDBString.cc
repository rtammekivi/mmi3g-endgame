/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-builtin-strlen */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 strlen=0x0804cc08 */
#include "CHBString.h"

extern "C" unsigned strlen(const char *text);
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" void *copyBytes(void *destination, const void *source, unsigned size) __asm__("FUN_08defb3c");
CHBString decodeWestern(const char *text, unsigned size) __asm__("FUN_08c7ac6c");
void encodeWestern(char *text, unsigned size, const CHBString &source, char replacement) __asm__("FUN_081b08b4");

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
                encodeWestern(text, size, (const CHBString &)source, '?');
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
