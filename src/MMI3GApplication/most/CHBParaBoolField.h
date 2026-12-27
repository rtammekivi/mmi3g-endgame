#ifndef CHBPARABOOLFIELD_H
#define CHBPARABOOLFIELD_H

#pragma interface
#include "CHBParameter.h"

class CHBBoolBits {
public:
    CHBBoolBits()
    {
        m_bits = 0;
        m_size = 0;
    }

    unsigned long long m_bits;
    unsigned char m_size;
};

class CHBParaBoolField : public CHBParameter {
public:
    CHBParaBoolField(const unsigned size);
    virtual ~CHBParaBoolField();
    virtual int recover();
    virtual int writeToStream(CHBStream *stream);
    virtual int readFromStream(CHBStream *stream, int statusOnly);
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();

    int setValueBool(int value, unsigned position) __asm__("FUN_08c57f80");
    int valueBool(unsigned position) const __asm__("FUN_08c58078");

private:
    CHBBoolBits m_value;
    CHBBoolBits m_setValue;
};

#endif
