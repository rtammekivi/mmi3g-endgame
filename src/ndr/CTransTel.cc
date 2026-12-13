/* asmtree-syms: _ZTV9CTransTel=0x08090ee0 _ZN9CTransTelC1Eiii=0x08064754 _ZN9CTransTelC1EiPKc=0x08064a00 _ZN9CTransTelD1Ev=0x08064a24 _ZN9CTransTelD0Ev=0x08064a60 _ZN9CTransTelaSERKS_=0x08064d10 */
#include <stdlib.h>
#include <string.h>
#include "CTrace.h"

class CTransTel {
public:
    CTransTel(int a, int b, int c);
    CTransTel(int size, const char *data);
    virtual ~CTransTel();
    CTransTel &operator=(const CTransTel &o);
    void setHeader(int id, int size, int a, int b, int c, int d) __asm__("FUN_080646cc");
    int assign(int size, const char *data) __asm__("FUN_08064908");
    int setId(int v) __asm__("FUN_08064aa8");
    int id() __asm__("FUN_08064ad4");
    int setLen(int v) __asm__("FUN_08064b04");
    int b() __asm__("FUN_08064b30");
    int d() __asm__("FUN_08064b60");
    int setValue(int len, const char *p) __asm__("FUN_08064b90");
    const char *value() __asm__("FUN_08064c30");
    int len() __asm__("FUN_08064c50");
    int append(int len, const char *p) __asm__("FUN_08064c80");

    int mSize;
    char *mData;
};

CTransTel::CTransTel(int a, int b, int c)
{
    mSize = 0;
    mData = 0;
    mData = (char *)malloc(24);
    if (mData == 0) {
        debugErr("CTransTel could not get required memory [%d Bytes]", 24);
    } else {
        mSize = 24;
        setHeader(0x10001, 24, a, b, c, 0);
    }
}

CTransTel::CTransTel(int size, const char *data)
{
    mSize = 0;
    mData = 0;
    assign(size, data);
}

CTransTel::~CTransTel()
{
    if (mData != 0) {
        free(mData);
        mData = 0;
    }
}

int CTransTel::setId(int v)
{
    if (mData == 0)
        return -1;
    memcpy(mData + 12, &v, 4);
    return 0;
}

int CTransTel::id()
{
    if (mData == 0)
        return -1;
    int v = -1;
    memcpy(&v, mData + 12, 4);
    return v;
}

int CTransTel::setLen(int v)
{
    if (mData == 0)
        return -1;
    memcpy(mData + 20, &v, 4);
    return v;
}

int CTransTel::b()
{
    if (mData == 0)
        return -1;
    int v = 0;
    memcpy(&v, mData + 8, 4);
    return v;
}

int CTransTel::d()
{
    if (mData == 0)
        return -1;
    int v = 0;
    memcpy(&v, mData + 16, 4);
    return v;
}

const char *CTransTel::value()
{
    if (mData == 0 || mSize <= 24)
        return 0;
    return mData + 24;
}

int CTransTel::len()
{
    if (mData == 0)
        return -1;
    int v = 0;
    memcpy(&v, mData + 20, 4);
    return v;
}

CTransTel &CTransTel::operator=(const CTransTel &o)
{
    if (this != &o)
        assign(o.mSize, o.mData);
    return *this;
}
