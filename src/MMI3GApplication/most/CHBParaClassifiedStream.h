#ifndef CHBPARACLASSIFIEDSTREAM_H
#define CHBPARACLASSIFIEDSTREAM_H

#pragma interface
#include "CHBLogFuncBase.h"
#include "CHBString.h"

class CHBParaClassifiedStream : public CHBParameter {
public:
    CHBParaClassifiedStream(unsigned short maxLength, const CHBString &type);
    virtual ~CHBParaClassifiedStream();
    virtual int type();
    virtual int recover();
    virtual int writeToStream(CHBStream *stream);
    virtual int readFromStream(CHBStream *stream, int statusOnly);
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();
    virtual void vf24();
    virtual void vf28();
    virtual int setValueStream(const CHBMessageStream *stream);

    int readLength(CHBStream *stream, unsigned short &length) __asm__("FUN_08c7d1ac");
    CHBString readType(CHBStream *stream) __asm__("FUN_08c7d33c");

private:
    unsigned short m_maxLength;
    CHBMessageStream m_value;
    CHBMessageStream m_setValue;
    CHBString m_type;
    CHBString m_setType;
};

#endif
