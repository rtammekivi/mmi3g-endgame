/* asmtree-syms: _ZN6ParserC2EPKcji=0x08080ed8 _ZN6ParserC1EPKcji=0x08080f00 */
#include <string.h>

void swap16(unsigned short *p) __asm__("FUN_08080846");
void swap16(unsigned short *p)
{
    unsigned short t = *p;
    unsigned char *s = (unsigned char *)&t;
    unsigned char *d = (unsigned char *)p;
    d[0] = s[1];
    d[1] = s[0];
}

unsigned long get32(const void *p) __asm__("FUN_080808a4");
unsigned long get32(const void *p)
{
    unsigned long v;
    memcpy(&v, p, 4);
    return v;
}

unsigned short get16(const void *p) __asm__("FUN_080808c4");
unsigned short get16(const void *p)
{
    unsigned short v;
    memcpy(&v, p, 2);
    return v;
}

long getLong(const void *p) __asm__("FUN_080808e8");
long getLong(const void *p)
{
    long v;
    memcpy(&v, p, 4);
    return v;
}

unsigned short getU16(const void *p) __asm__("FUN_08080908");
unsigned short getU16(const void *p)
{
    unsigned short v;
    memcpy(&v, p, 2);
    return v;
}

struct BitStream {
    const unsigned char *p;
    int ok;
    unsigned acc;
    int nbits;
};

void bitInit(BitStream *s, const unsigned char *p) __asm__("FUN_0808092c");
void bitInit(BitStream *s, const unsigned char *p)
{
    if (s) {
        s->p = p;
        s->nbits = 0;
        s->acc = 0;
        s->ok = 1;
    }
}

char *rleDecode(const char *src, char *dst, int size, int *len) __asm__("FUN_08080a12");

char *rleDecode(const char *src, char *dst, int size) __asm__("FUN_08080b00");
char *rleDecode(const char *src, char *dst, int size)
{
    return rleDecode(src, dst, size, 0);
}

struct BitWriter {
    char *buf;
    int pos;
    int size;
    int ok;
    unsigned acc;
    int nbits;
};

void bitWriterInit(BitWriter *w, char *buf, int size) __asm__("FUN_08080b18");
void bitWriterInit(BitWriter *w, char *buf, int size)
{
    memset(w, 0, sizeof(*w));
    w->buf = buf;
    w->size = size;
    w->ok = 1;
}

char *rleEncode(char *s, int *len) __asm__("FUN_08080c4c");

char *rleEncode(char *s) __asm__("FUN_08080d54");
char *rleEncode(char *s)
{
    return rleEncode(s, 0);
}

class Parser {
public:
    Parser(const char *buf, unsigned pos, int x);
    int hex(int n) __asm__("FUN_08080d6c");
    int dec(int n) __asm__("FUN_08080e06");
    void setDelims(const char *d) __asm__("FUN_08080e74");
    void set(const char *buf, unsigned pos, int x) __asm__("FUN_08080e84");
    void reset() __asm__("FUN_08080f28");
    int atEnd() __asm__("FUN_08080f58");
    const char *current() __asm__("FUN_08080f70");

    const char *m_buf;
    int m_len;
    int m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
    int m_count;
    int m_x;
};

int Parser::hex(int n)
{
    if (!m_ok)
        return 0;
    int v = 0;
    while (n) {
        if (m_pos >= m_len) {
            m_ok = 0;
            return 0;
        }
        char c = m_buf[m_pos];
        v <<= 4;
        if ((unsigned char)(c - '0') <= 9)
            v += c - '0';
        else if ((unsigned char)(c - 'A') <= 5)
            v += c - 'A' + 10;
        else if ((unsigned char)(c - 'a') <= 5)
            v += c - 'a' + 10;
        n--;
        m_pos++;
    }
    m_count++;
    return v;
}

int Parser::dec(int n)
{
    if (!m_ok)
        return 0;
    int v = 0;
    while (n) {
        if (m_pos >= m_len) {
            m_ok = 0;
            return 0;
        }
        char c = m_buf[m_pos];
        v *= 10;
        if ((unsigned char)(c - '0') < 10)
            v += c - '0';
        n--;
        m_pos++;
    }
    m_count++;
    return v;
}

void Parser::setDelims(const char *d)
{
    m_delims = d;
}

void Parser::set(const char *buf, unsigned pos, int x)
{
    m_buf = buf;
    m_pos = pos;
    m_x = x;
    m_count = 0;
    m_delims = " \t\r\n";
    m_skip = 1;
    if (buf) {
        m_len = strlen(buf);
        m_ok = 1;
    } else {
        m_ok = 0;
        m_len = 0;
    }
}

Parser::Parser(const char *buf, unsigned pos, int x)
{
    m_buf = 0;
    m_len = 0;
    m_pos = 0;
    m_delims = 0;
    m_skip = 1;
    m_ok = 0;
    m_count = 0;
    m_x = 1;
    set(buf, pos, x);
}

void Parser::reset()
{
    m_buf = 0;
    m_len = 0;
    m_pos = 0;
    m_delims = 0;
    m_skip = 1;
    m_ok = 0;
    m_count = 0;
    m_x = 1;
    set(0, 0, 0);
}

int Parser::atEnd()
{
    return m_buf[m_pos] == 0;
}

const char *Parser::current()
{
    if (!m_buf)
        return 0;
    return m_buf + m_pos;
}
