#ifndef NAVLIBS_UTIL_PARSER_H
#define NAVLIBS_UTIL_PARSER_H

class Parser {
public:
    Parser();
    Parser(const char *buf, int x);
    Parser(const char *buf, unsigned pos, int x);
    int hex(int n);
    int dec(int n);
    void setDelims(const char *d);
    void set(const char *buf, unsigned pos, int x);
    int atEnd();
    const char *current();
    void skipDelims();
private:
    const char *m_buf;
    unsigned m_len;
    unsigned m_pos;
    const char *m_delims;
    int m_skip;
    int m_ok;
    int m_count;
    int m_x;
};

#endif
