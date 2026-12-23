/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKj=0x080784cc _ZN7CHBListIiEC1Ei=0x080728b0 _ZN7CHBListIiED1Ev=0x080728e0 _ZN7CHBListIcEC1Ei=0x08386b84 _ZN7CHBListIcED1Ev=0x0835cd58 */
#define CHBSTRING_IMPL
#include "CHBIStreamMOSTRead.h"
#include "CHBList.h"

CHBString decodeWestern(const char *text, int size) __asm__("FUN_08c7ac6c");

template <> CHBList<int>::CHBList(int capacity);
template <> CHBList<int>::~CHBList();
template <> int &CHBList<int>::operator[](int index) __asm__("FUN_08073230");
template <> void CHBList<int>::append(const int &value) __asm__("FUN_0806dfe8");
template <> CHBList<char>::CHBList(int capacity);
template <> CHBList<char>::~CHBList();
template <> char &CHBList<char>::operator[](int index) __asm__("FUN_0835cd80");
template <> void CHBList<char>::append(const char &value) __asm__("FUN_0832bf24");

extern const CHBTraceInfo traceReadBytes __asm__("d_09d1025c");
extern const CHBTraceInfo traceReadStream __asm__("d_09d10268");
extern const CHBTraceInfo traceReadUnicode __asm__("d_09d10274");
extern const CHBTraceInfo traceReadText __asm__("d_09d10280");
extern const CHBTraceInfo traceReadString __asm__("d_09d1028c");
extern const CHBTraceInfo traceReadUInt16 __asm__("d_09d102b0");
extern const int endOfUnicode __asm__("d_0985a08c");
extern const char endOfText __asm__("d_0985a090");
extern const char s_noUInt16[] __asm__("s_0985a128");
extern const char s_noStream[] __asm__("s_0985a1b0");
extern const char s_unicodeTooLong[] __asm__("s_0985a204");
extern const char s_unicodeNotTerminated[] __asm__("s_0985a248");
extern const char s_noUnicode[] __asm__("s_0985a2a4");
extern const char s_textTooLong[] __asm__("s_0985a2f0");
extern const char s_textNotTerminated[] __asm__("s_0985a330");
extern const char s_noText[] __asm__("s_0985a388");
extern const char s_empty[] __asm__("s_0985a3d4");
extern const char s_unknownEncoding[] __asm__("s_0985a3d8");

enum { TEXT_UNICODE = 0, TEXT_LATIN1 = 1, TEXT_UTF8 = 2 };

void CHBIStreamMOSTRead::readVal(unsigned short &val)
{
    CHBTrace trace(&traceReadUInt16);
    unsigned value = 0;
    if (!m_failed) {
        unsigned char data[2] = {0, 0};
        if (m_stream->readBytes(data, 2) == 2) {
            value = data[0];
            value <<= 8;
            value |= data[1];
        } else {
            m_failed = 1;
        }
    }
    if (m_failed)
        trace.info(s_noUInt16);
    val = value;
}

void CHBIStreamMOSTRead::readStream(CHBLogdevStream &val, int toEnd)
{
    CHBTrace trace(&traceReadStream);
    if (m_failed)
        return;
    val.reset(0);
    int size = 0;
    if (toEnd)
        size = 0x1000;
    else
        readVal(size);
    if (m_failed)
        return;
    if (size < 0)
        size = 0;
    if (!atEnd() && size > 0) {
        unsigned char data = 0;
        int count = 0;
        if (toEnd) {
            while (!atEnd()) {
                readVal(data);
                val.write(&data, 1);
            }
        } else {
            while (count < size && !m_failed) {
                count++;
                readVal(data);
                val.write(&data, 1);
            }
        }
    } else if (size != 0) {
        trace.info(s_noStream);
        m_failed = 1;
    }
}

void CHBIStreamMOSTRead::readBytes(int size, CHBLogdevStream &val)
{
    CHBTrace trace(&traceReadBytes);
    val.reset(0);
    if (m_failed)
        return;
    if (size != 0) {
        unsigned char data = 0;
        int count = 0;
        while (count < size && !m_failed) {
            count++;
            readVal(data);
            val.write(&data, 1);
        }
    }
}

void CHBIStreamMOSTRead::readUnicode(int maxLength, CHBString &val, int)
{
    CHBTrace trace(&traceReadUnicode);
    CHBList<int> text(maxLength);
    if (maxLength <= 0)
        maxLength = 1;
    if (!atEnd()) {
        int isOpen = 1;
        short character = 0;
        int length = 0;
        while (!atEnd() && isOpen) {
            length++;
            readVal(character);
            text.append(character);
            if (character == 0)
                isOpen = 0;
        }
        if (length >= maxLength) {
            trace.info(s_unicodeTooLong);
            m_failed = 1;
        }
        if (isOpen) {
            trace.info(s_unicodeNotTerminated);
            m_failed = 1;
            text.append(endOfUnicode);
        }
    } else {
        trace.info(s_noUnicode);
        m_failed = 1;
    }
    if (text.count() == 0)
        text.append(endOfUnicode);
    val = CHBString((const unsigned *)&text[0]);
}

void CHBIStreamMOSTRead::readText(int encoding, int maxLength, CHBString &val, int)
{
    CHBTrace trace(&traceReadText);
    CHBList<char> text(maxLength);
    if (maxLength <= 0)
        maxLength = 1;
    if (!atEnd()) {
        int isOpen = 1;
        signed char character = 0;
        int length = 0;
        while (!atEnd() && isOpen) {
            length++;
            readVal(character);
            text.append((const char &)character);
            if (character == 0)
                isOpen = 0;
        }
        if (length >= maxLength) {
            trace.info(s_textTooLong);
            m_failed = 1;
        }
        if (isOpen) {
            trace.info(s_textNotTerminated);
            m_failed = 1;
            text.append(endOfText);
        }
    } else {
        trace.info(s_noText);
        m_failed = 1;
    }
    if (text.count() == 0)
        text.append(endOfText);
    if (encoding == TEXT_LATIN1 && text.count() > 0)
        {
        int size = text.count() - 1;
        val = decodeWestern(&text[0], size);
    }
    else
        val = CHBString(&text[0]);
}

void CHBIStreamMOSTRead::readVal(int maxLength, CHBString &val, int options)
{
    CHBTrace trace(&traceReadString);
    if (m_failed) {
        val = CHBString(s_empty);
    } else {
        signed char encoding;
        readVal(encoding);
        switch (encoding) {
        case TEXT_UNICODE:
            readUnicode(maxLength, val, options);
            break;
        case TEXT_LATIN1:
        case TEXT_UTF8:
            readText(encoding, maxLength, val, options);
            break;
        default:
            trace.info(s_unknownEncoding);
            m_failed = 1;
            break;
        }
    }
}
