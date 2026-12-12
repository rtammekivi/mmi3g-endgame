#include <string.h>
#include "../navlibs-util/parser.h"
#include "../navlibs-util/bitstream.h"

char Parser::getChar()
{
    char c = 0;
    if (m_ok) {
        c = m_buf[m_pos];
        if (c) {
            m_pos++;
            m_count++;
            skipDelims();
        } else {
            m_ok = 0;
            c = 0;
        }
    }
    return c;
}

char Parser::peekChar()
{
    if (!m_ok)
        return 0;
    char c = m_buf[m_pos];
    if (!c) {
        m_ok = 0;
        return 0;
    }
    return c;
}

char *Parser::quoted(char *dst, unsigned size)
{
    if (!dst)
        return 0;
    memset(dst, 0, size);
    if (!m_ok)
        return 0;
    if (!m_buf[m_pos]) {
        m_ok = 0;
        return 0;
    }
    while (m_buf[m_pos]) {
        if (m_buf[m_pos] == '"') {
            m_pos++;
            break;
        }
        m_pos++;
    }
    if (!m_buf[m_pos]) {
        m_ok = 0;
        return 0;
    }
    unsigned n = 0;
    int esc = 0;
    for (;;) {
        if (!esc && m_buf[m_pos] == '"') {
            skipToken();
            return dst;
        }
        if (n >= size) {
            m_ok = 0;
            return 0;
        }
        if (esc) {
            switch (m_buf[m_pos]) {
            case 'r':
                dst[n++] = '\r';
                break;
            case 'n':
                dst[n++] = '\n';
                break;
            case 't':
                dst[n++] = '\t';
                break;
            case 'f':
                dst[n++] = '\f';
                break;
            default:
                dst[n++] = m_buf[m_pos];
                break;
            }
            esc = 0;
            m_pos++;
        } else if (m_buf[m_pos] == '\\') {
            esc = 1;
            m_pos++;
        } else {
            dst[n++] = m_buf[m_pos];
            m_pos++;
        }
        if (!m_buf[m_pos]) {
            m_ok = 0;
            return 0;
        }
    }
}

int Parser::expect(const char *s)
{
    if (s) {
        int n = strlen(s);
        if (!compare(m_buf + m_pos, s, n)) {
            m_pos += n;
            skipDelims();
            m_count++;
            return 1;
        }
    }
    return 0;
}

int bitRead(BitStream *s, unsigned *out, int n)
{
    if (!s)
        return -1;
    if (!out || n <= 0 || n > 32 || !s->ok) {
        s->ok = 0;
        return -1;
    }
    int have = s->nbits;
    unsigned v = 0;
    int shift = 0;
    for (;;) {
        if (have >= n)
            break;
        if (have > 0) {
            n -= have;
            v |= s->acc << shift;
            shift += have;
            have = 0;
            s->nbits = 0;
            s->acc = 0;
        }
        unsigned c = *s->p;
        if (c < 37) {
            s->ok = 0;
            return -1;
        }
        c -= 37;
        if (c > 127) {
            s->ok = 0;
            return -1;
        }
        s->acc |= c << have;
        s->nbits = have + 7;
        have = s->nbits;
        s->p++;
    }
    *out = v | (s->acc & ((1u << n) - 1)) << shift;
    s->nbits = have - n;
    s->acc >>= n;
    return 0;
}

char *rleDecode(const char *src, char *dst, int size, int *len)
{
    int n = 0;
    int i = 0;
    if (!src || !dst)
        return 0;
    while (src[i]) {
        if (src[i] == '\xa8') {
            char ch = src[i + 1];
            int cnt = 3;
            i += 2;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if (src[i] == '\xa9') {
            char ch = src[i + 1];
            int cnt = (unsigned char)src[i + 2] - 0x21;
            i += 3;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if ((unsigned char)src[i] > 0xa9) {
            int cnt = (unsigned char)src[i] - 0xa8;
            i++;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = '%';
                n++;
            }
        } else {
            if (n < size)
                dst[n] = src[i];
            n++;
            i++;
        }
    }
    if (len)
        *len = n;
    if (n < size) {
        dst[n] = 0;
        return dst;
    }
    return 0;
}

int stricmp(const char *a, const char *b)
{
    int d;
    unsigned char ca;
    do {
        int c = (unsigned char)*a++;
        int cb = (unsigned char)*b++;
        if ((unsigned)(c - 'a') < 26)
            c ^= 0x20;
        ca = c;
        if ((unsigned)(cb - 'a') < 26)
            cb ^= 0x20;
        d = ca - cb;
    } while (!(d != 0 || ca == 0));
    return d;
}

int strnicmp(const char *a, const char *b, int n)
{
    int d = 0;
    while (n) {
        unsigned char ca = *a++;
        unsigned char cb = *b++;
        if (ca >= 'a' && ca <= 'z')
            ca ^= 0x20;
        if (cb >= 'a' && cb <= 'z')
            cb ^= 0x20;
        d = ca - cb;
        if (d != 0 || ca == 0)
            break;
        n--;
    }
    return d;
}
