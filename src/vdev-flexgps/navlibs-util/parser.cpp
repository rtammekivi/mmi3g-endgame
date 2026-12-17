#include <stdio.h>
#include <string.h>
#include "parser.h"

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

Parser::Parser(const char *buf, int x)
{
    m_buf = buf;
    m_pos = 0;
    m_x = x;
    m_count = 0;
    m_delims = " \t\r\n";
    m_skip = 1;
    if (buf) {
        m_len = 0;
        m_ok = 0;
        m_len = strlen(buf);
        m_ok = 1;
    } else {
        m_ok = 0;
        m_len = 0;
    }
}

Parser::Parser(const char *buf, unsigned pos, int x)
{
    m_buf = buf;
    m_pos = pos;
    m_x = x;
    m_count = 0;
    m_delims = " \t\r\n";
    m_skip = 1;
    if (buf) {
        m_len = 0;
        m_ok = 0;
        m_len = strlen(buf);
        m_ok = 1;
    } else {
        m_ok = 0;
        m_len = 0;
    }
}

Parser::Parser()
{
    m_buf = 0;
    m_pos = 0;
    m_x = 0;
    m_count = 0;
    m_delims = " \t\r\n";
    m_skip = 1;
    m_ok = 0;
    m_len = 0;
}

int Parser::atEnd()
{
    if (m_buf && m_buf[m_pos])
        return 0;
    return 1;
}

const char *Parser::current()
{
    if (!m_buf)
        return 0;
    return m_buf + m_pos;
}

void Parser::skipDelims()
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

void Parser::skipToken()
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

unsigned long Parser::hexValue()
{
    if (!m_ok)
        return 0;
    unsigned long v = 0;
    if (sscanf(m_buf + m_pos, " %lx", &v) != 1) {
        m_ok = 0;
        return 0;
    }
    skipToken();
    return v;
}

float Parser::floatValue()
{
    if (!m_ok)
        return 0;
    float v = 0;
    if (sscanf(m_buf + m_pos, " %f", &v) != 1) {
        m_ok = 0;
        return 0;
    }
    skipToken();
    return v;
}

long Parser::longValue()
{
    if (!m_ok)
        return 0;
    long v = 0;
    if (sscanf(m_buf + m_pos, " %ld", &v) != 1 && m_skip) {
        m_ok = 0;
        return 0;
    }
    skipToken();
    return v;
}

char Parser::getChar()
{
    if (!m_ok)
        return 0;
    char c;
    if (m_buf[m_pos]) {
        c = m_buf[m_pos];
        m_pos++;
        m_count++;
        skipDelims();
    } else {
        c = 0;
        m_ok = 0;
    }
    return c;
}

char Parser::peekChar()
{
    if (!m_ok)
        return 0;
    char c;
    if (m_buf[m_pos]) {
        c = m_buf[m_pos];
    } else {
        c = 0;
        m_ok = 0;
    }
    return c;
}
