#ifndef CHBPARASTREAM_H
#define CHBPARASTREAM_H

#pragma interface
#include "CHBLogFuncBase.h"

class CHBParaStream : public CHBParameter {
public:
    CHBParaStream();
    CHBParaStream(unsigned maxLength);
    virtual ~CHBParaStream();
    virtual int recover() __asm__("FUN_0809babc");
    virtual int writeToStream(CHBStream *stream) __asm__("FUN_0809bb24");
    virtual int readFromStream(CHBStream *stream, int statusOnly) __asm__("FUN_0809bba4");
    virtual int validateStream(CHBStream *stream) __asm__("FUN_0809bd00");
    virtual void vf24();
    virtual void vf28();
    virtual int setValue(const CHBMessageStream &stream);

    unsigned maxLength() __asm__("FUN_0809be2c");
    int setValueStream(const CHBMessageStream *stream) __asm__("FUN_0809b988");

    CHBMessageStream m_requested;
    CHBMessageStream m_current;
    int m_limited;
    unsigned m_maxLength;
};

#endif
