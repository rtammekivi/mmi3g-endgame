#ifndef CHBPARABOOL_H
#define CHBPARABOOL_H

#pragma interface

#include "CHBParameter.h"

class CHBParaBool : public CHBParameter {
public:
    CHBParaBool(int value);
    virtual int recover() __asm__("FUN_0809e6fc");
    virtual int readFromStream(CHBStream *stream, int statusOnly) __asm__("FUN_0809e7d8");
    virtual int validateStream(CHBStream *stream) __asm__("FUN_0809e8c4");
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual int set(int value);

    int m_requested;
    int m_current;
};

#endif
