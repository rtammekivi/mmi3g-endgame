/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-cse-skip-blocks */
/* asmtree-syms: _ZN9CTextLineC1EPKc=0x08e7cbcc _ZTV9CTextLine=0x0986f5cc */
#pragma interface
#include "CGrmSendOption.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern char grmErrorTrace[] __asm__("d_09b0dad8");
extern const char s_hierarchical[] __asm__("s_0941b1d4");
extern const char s_routeInfo[] __asm__("s_0941b1dc");
extern const char s_options[] __asm__("s_0941b1e4");
extern const char s_unsupported[] __asm__("s_0941b20c");

extern const char s_separator[] __asm__("s_0941b1d0");

class CTextStream {
public:
    virtual operator const char *() const;
    virtual CTextStream &operator<<(const char *text);
    virtual void v2();
    virtual void v3();
    virtual CTextStream &operator<<(int value);
};

class CTextLine : public CTextStream {
public:
    CTextLine(const char *text);
    virtual operator const char *() const;

private:
    char m_text[256];
    int m_length;
};

int CGrmSendOption::findRouteInfoOption(unsigned type, int *option) const
{
    int found = 1;
    switch (type) {
    case 0:
        *option = 0;
        break;
    case 1:
        found = 0;
        break;
    case 2:
        *option = 3;
        break;
    case 3:
        *option = 4;
        break;
    case 4:
        *option = 5;
        break;
    case 5:
        *option = 6;
        break;
    case 6:
        *option = 7;
        break;
    case 7:
        *option = 8;
        break;
    case 8:
        *option = 9;
        break;
    default:
        found = 0;
        break;
    }
    return found;
}

void COptionSet256::write(CTextStream &stream)
{
    int number = 0;
    for (unsigned word = 0; word <= 7; word++) {
        unsigned mask = 1;
        for (unsigned bit = 0; bit <= 31; bit++) {
            if (m_words.at(word) & mask) {
                stream << number;
                stream << s_separator;
            }
            mask <<= 1;
            number++;
        }
    }
}

void COptionSet32::write(CTextStream &stream)
{
    int number = 0;
    for (unsigned word = 0; word < 1; word++) {
        unsigned mask = 1;
        for (unsigned bit = 0; bit <= 31; bit++) {
            if (m_words.at(word) & mask) {
                stream << number;
                stream << s_separator;
            }
            mask <<= 1;
            number++;
        }
    }
}

void COptionSet256::set(int option)
{
    m_words.at(wordIndex(option)) |= bitMask(option);
}

int COptionSet256::isSet(int option) const
{
    return (m_words.at(wordIndex(option)) & bitMask(option)) != 0;
}

void COptionSet32::set(int option)
{
    m_words.at(wordIndex(option)) |= bitMask(option);
}

int COptionSet32::isSet(int option) const
{
    return (m_words.at(wordIndex(option)) & bitMask(option)) != 0;
}

void CGrmSendOption::set(unsigned type)
{
    int option;
    if (findRouteInfoOption(type, &option))
        m_hierarchical.set(option);
    else
        m_routeInfo.set(type);
}

int CGrmSendOption::isSet(unsigned type) const
{
    int option;
    if (findRouteInfoOption(type, &option))
        return m_hierarchical.isSet(option);
    else
        return m_routeInfo.isSet(type);
}

void CGrmSendOption::trace()
{
    CTextLine hierarchical(s_hierarchical);
    m_hierarchical.write(hierarchical);
    CTextLine routeInfo(s_routeInfo);
    m_routeInfo.write(routeInfo);
    navTrace(grmTrace, s_options, (const char *)hierarchical, (const char *)routeInfo);
}

void CGrmSendOption::select(const CSectionTypes &types)
{
    for (unsigned i = 0; i < types.count(); i++) {
        unsigned type = types.at(i);
        setHierarchical(type);
        switch (type) {
        case 23:
        case 24:
            navTrace(grmErrorTrace, s_unsupported, i, type);
            break;
        }
    }
    trace();
}

void CGrmSendOption::select(const CRouteInfoTypes &types)
{
    for (unsigned i = 0; i < types.count(); i++)
        set(types.at(i));
    trace();
}
