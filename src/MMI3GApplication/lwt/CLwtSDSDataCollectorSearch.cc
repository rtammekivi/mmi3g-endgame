/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: strlen=0x0804cc08 */
#pragma interface

#include "CISLitSearch.h"
#include "CLwtSDSDataCollector.h"
#include "lwtTracing.h"

extern "C" unsigned strlen(const char *text);

extern const char identifierNotEncoded[] __asm__("s_09921fc8");
extern const char textFormat[] __asm__("s_09922014");
extern const char typeNotSupported[] __asm__("s_0992201c");

class CLwtSDSDataCollectorSearch : public CLwtSDSDataCollectorBase {
public:
    enum { PhonemeSize = 256, PhonemeFlags = 373, BufferSize = 1024 };

    virtual int getData(int type, char *buffer, int size) __asm__("FUN_08f22b4c");
    virtual int moveToFirst() __asm__("FUN_08f22a48");
    virtual int moveToNext() __asm__("FUN_08f22a98");

private:
    CISLitSearch *m_search;
    const char *m_text;
    char m_phoneme[PhonemeSize];
    CISLitLocation m_location;
    int m_276[2];
    int m_isLatin1;
    const char *m_separator;
};

int CLwtSDSDataCollectorSearch::moveToFirst()
{
    int isFound = 0;
    if (m_search) {
        int state;
        m_text = m_search->getFirstText(&state, PhonemeSize, m_phoneme, &m_location, 0, 0);
        if (m_text)
            isFound = 1;
    }
    return isFound;
}

int CLwtSDSDataCollectorSearch::moveToNext()
{
    int isFound = 0;
    if (m_search) {
        int state;
        m_text = m_search->getNextText(&state, PhonemeSize, m_phoneme, &m_location, 0, 0);
        if (m_text)
            isFound = 1;
    }
    return isFound;
}

int CLwtSDSDataCollectorBase::writeIdentifier(char *text, int size, const CISLitLocation &location)
{
    int length = -1;
    unsigned long long identifier = ((unsigned long long)(unsigned)location.m_block << 16) + (unsigned short)location.m_index;
    if (encodeIdentifier(text, size, identifier))
        length = 7;
    else
        lwtTrace(lwtTraceInfo, identifierNotEncoded);
    return length;
}

int CLwtSDSDataCollectorSearch::getData(int type, char *buffer, int size)
{
    char text[BufferSize];
    int length = 0;
    switch (type) {
    case ColumnText:
        if (m_isLatin1) {
            length = navPrint(buffer, size, textFormat, m_text);
            buffer[length] = 0;
            if (convertToUtf8(buffer, size, text, sizeof text))
                length = strlen(buffer);
        } else {
            length = navPrint(buffer, size, textFormat, m_text);
            buffer[length] = 0;
        }
        break;
    case ColumnPhoneme:
        length = formatPhoneme(buffer, size, m_phoneme, PhonemeFlags, m_separator);
        break;
    case ColumnIdentifier:
        length = writeIdentifier(buffer, size, m_location);
        break;
    default:
        lwtTrace(lwtTraceInfo, typeNotSupported, type);
        break;
    }
    return length;
}
