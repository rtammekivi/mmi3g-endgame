#ifndef CLWTTEXTQUERY_H
#define CLWTTEXTQUERY_H

#pragma interface

#include "CISLitColumns.h"

class ITextSource;

struct CLwtTextResult {
    CLwtTextResult();

    char m_text[424];
};

class CLwtTextQueryBuffer {
public:
    ~CLwtTextQueryBuffer();

private:
    int m_values[630];
};

class CLwtTextQuery {
public:
    enum { LanguageSchema = 7000 };

    CLwtTextQuery(const char *format, const char *language, ITextSource *source);
    CLwtTextQuery(const char *format, int schema, void *source);
    int getCodes(int country, int table, int code, int maximum, int *codes) __asm__("FUN_08cce1a4");
    int convert(int country, int table, char *text) __asm__("FUN_08cce590");

private:
    int m_values[31];
    CLwtTextQueryBuffer m_buffer;
};

class CLwtColumns : public CISLitColumns {
public:
    CLwtColumns();
};

#endif
