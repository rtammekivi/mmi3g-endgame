#ifndef NAVLIBS_UTIL_PARSER_H
#define NAVLIBS_UTIL_PARSER_H

int strnicmp(const char *a, const char *b, int n) __asm__("FUN_0805ac00");

class Parser {
public:
    Parser();
    Parser(const char *buf, int x);
    Parser(const char *buf, unsigned pos);
    Parser(const char *buf, unsigned pos, int x);
    int hex(int n);
    int dec(int n);
    void setDelims(const char *d);
    void set(const char *buf, unsigned pos, int x);
    int atEnd();
    const char *current();
    void skipDelims();
    void skipToken();
    unsigned long hexValue();
    float floatValue();
    long longValue();
    char *quoted(char *dst, unsigned size);
    char *token(char *dst, unsigned size);
    int compare(const char *a, const char *b, int n);
    char getChar() __asm__("FUN_08059de0");
    char peekChar() __asm__("FUN_08059e80");
    int expect(const char *s) __asm__("FUN_0805a420");
    void setSkip(int skip) { m_skip = skip; }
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
