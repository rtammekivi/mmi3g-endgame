#include <string.h>
#include "parser.h"

inline void Parser::skipDelims()
{
    if (!m_ok)
        return;
    while (m_buf[m_pos]) {
        int i = 0;
        int found = 0;
        while (!found && m_delims[i]) {
            if (m_buf[m_pos] == m_delims[i])
                found = 1;
            i++;
        }
        if (!found)
            return;
        m_pos++;
        if (!m_skip)
            return;
    }
}

inline void Parser::skipToken()
{
    if (!m_ok)
        return;
    int found = 0;
    if (!m_buf[m_pos]) {
        m_ok = 0;
        return;
    }
    while (m_buf[m_pos]) {
        int i = 0;
        while (!found && m_delims[i]) {
            if (m_buf[m_pos] == m_delims[i])
                found = 1;
            i++;
        }
        if (found)
            break;
        m_pos++;
    }
    m_count++;
    skipDelims();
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
        } else {
            if (m_buf[m_pos] == '\\')
                esc = 1;
            else
                dst[n++] = m_buf[m_pos];
            m_pos++;
        }
        if (!m_buf[m_pos]) {
            m_ok = 0;
            return 0;
        }
    }
}

char *Parser::token(char *dst, unsigned size)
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
    unsigned n = 0;
    while (m_buf[m_pos]) {
        int i = 0;
        int found = 0;
        while (!found && m_delims[i]) {
            if (m_buf[m_pos] == m_delims[i])
                found = 1;
            i++;
        }
        if (found)
            break;
        if (n < size - 1)
            dst[n++] = m_buf[m_pos++];
        else
            m_pos++;
    }
    skipToken();
    dst[n] = 0;
    return dst;
}

int Parser::compare(const char *a, const char *b, int n)
{
    if (!a || !b)
        return 0;
    if (m_x)
        return strncmp(a, b, n);
    return strnicmp(a, b, n);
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
