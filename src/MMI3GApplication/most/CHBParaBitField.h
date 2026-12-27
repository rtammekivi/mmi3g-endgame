#ifndef CHBPARABITFIELD_H
#define CHBPARABITFIELD_H

#pragma interface
#include "CHBParameter.h"

class CHBMaskedBits {
public:
    CHBMaskedBits()
    {
        m_mask = 0;
        m_size = 0;
        m_bits = 0;
    }

    unsigned long long m_bits;
    unsigned long long m_mask;
    unsigned char m_size;
};

class CHBParaBitField : public CHBParameter {
public:
    CHBParaBitField(unsigned char size, int packed);
    virtual ~CHBParaBitField();
    virtual int recover();
    virtual int writeToStream(CHBStream *stream);
    virtual int readFromStream(CHBStream *stream, int statusOnly);
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();

    int setValueBit(int value, unsigned position) __asm__("FUN_08c58710");
    int valueBit(unsigned position) const __asm__("FUN_08c58804");

private:
    int isInRange(CHBMaskedBits bits) const __asm__("FUN_08c5884c");

    CHBMaskedBits m_value;
    CHBMaskedBits m_setValue;
    int m_packed;
};

#endif
