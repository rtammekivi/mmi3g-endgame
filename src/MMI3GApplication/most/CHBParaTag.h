#ifndef CHBPARATAG_H
#define CHBPARATAG_H

#pragma interface
#include "CHBLogFuncBase.h"

struct CHBByteRange;

class CHBParaTag : public CHBParameter {
public:
    CHBParaTag(int value);
    CHBParaTag(unsigned long value);
    CHBParaTag(int value, const void *range);
    CHBParaTag(int value, const CHBByteRange *range);
    virtual ~CHBParaTag();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual unsigned short value();

    int read(CHBMessageStream *stream, int statusOnly) __asm__("FUN_0809daf0");
    int setCurrentValue(unsigned short value) __asm__("FUN_0809d2f4");
    int write(CHBMessageStream *stream) __asm__("FUN_0809d9d8");
    unsigned short currentValue() __asm__("FUN_0809d2a8");
    unsigned long currentLongValue() __asm__("FUN_0809d514");

    int m_12[2];
    const void *const m_range;
};

#endif
