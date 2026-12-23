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

private:
    int m_values[31];
    CLwtTextQueryBuffer m_buffer;
};

class CLwtColumns : public CISLitColumns {
public:
    CLwtColumns();
};

#endif
