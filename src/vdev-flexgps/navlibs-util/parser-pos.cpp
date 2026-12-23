#include <string.h>
#include "parser.h"

extern const char s_08089614[];

Parser::Parser(const Parser &)
{
    m_buf = 0;
    m_pos = 0;
    m_x = 0;
    m_count = 0;
    m_delims = s_08089614;
    m_skip = 1;
    m_ok = 0;
    m_len = 0;
}

Parser::Parser(const char *buf, unsigned pos)
{
    m_buf = buf;
    m_pos = pos;
    m_x = 0;
    m_count = 0;
    m_delims = s_08089614;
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
