#ifndef NDR_CVALUE_H
#define NDR_CVALUE_H

#pragma interface

class CValue {
public:
    CValue() __asm__("FUN_08048910");
    CValue(const char *s) __asm__("FUN_08048254");
    virtual ~CValue();
    CValue &operator=(const CValue &v) __asm__("FUN_08047248");
    void clear(short type) __asm__("FUN_08047de8");

    void *mData;
    int mSize;
    int mCount;
};

#endif
