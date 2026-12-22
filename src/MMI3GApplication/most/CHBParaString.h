#ifndef CHBPARASTRING_H
#define CHBPARASTRING_H

#pragma interface
#include "CHBLogFuncBase.h"
#include "CHBString.h"

enum {
    ENCODING_UCS2 = 0,
    ENCODING_LATIN1 = 1,
    ENCODING_UTF8 = 2,
    ENCODING_UNKNOWN = 0xff,
    ENCODING_AUTOMATIC = 0x100
};

typedef CHBString (*CHBStringDecoder)(const char *text, int size);
typedef int (*CHBStringEncoder)(const CHBString &string, char *text, int size, char replacement);

class CHBParaString : public CHBParameter {
public:
    CHBParaString(const CHBString &value, CHBStringDecoder decoder, CHBStringEncoder encoder, char replacement);
    CHBParaString(const CHBString &value, unsigned maxLength, int truncate, CHBStringDecoder decoder,
        CHBStringEncoder encoder, char replacement);
    virtual ~CHBParaString();
    virtual int recover();
    virtual int writeToStream(CHBStream *stream);
    virtual int readFromStream(CHBStream *stream, int statusOnly);
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();
    virtual void vf24();
    virtual int setValueString(const CHBString &value);

    const CHBString &getValue() const __asm__("FUN_08c57118");
    int setEncoding(int encoding) __asm__("FUN_08c57314");
    CHBString decodeUcs2(const char *data, unsigned count) __asm__("FUN_08c57388");
    char *encodeUcs2(CHBString string) __asm__("FUN_08c57760");

private:
    CHBString m_value;
    CHBString m_setValue;
    int m_encoding;
    unsigned m_maxLength;
    int m_limited;
    int m_truncate;
    CHBStringDecoder m_decoder;
    CHBStringEncoder m_encoder;
    char m_replacement;
};

#endif
