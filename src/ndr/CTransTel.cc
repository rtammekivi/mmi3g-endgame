/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fweb */
/* asmtree-syms: _ZTV9CTransTel=0x08090ee0 _ZN9CTransTelC1Eiii=0x08064754 _ZN9CTransTelC1EiPKc=0x08064a00 _ZN9CTransTelD1Ev=0x08064a24 _ZN9CTransTelD0Ev=0x08064a60 _ZN9CTransTelaSERKS_=0x08064d10 _ZN9CTransTelC1EiiiR6CValue=0x080647e0 */
#include <stdlib.h>
#include <string.h>
#include "CTrace.h"
#include "CValue.h"

class CTransTel {
public:
    CTransTel(int a, int b, int c);
    CTransTel(int size, const char *data);
    CTransTel(int a, int b, int c, CValue &v);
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

CTransTel::CTransTel(int a, int b, int c, CValue &v)
{
    mSize = 0;
    mData = 0;
    int n = v.totalSize() + 24;
    if (n > 0x7d00) {
        mData = (char *)malloc(24);
        mSize = 24;
        if (mData == 0)
            debugErr("CTransTel could not get required memory [%d Bytes]", 24);
        else
            setHeader(0x10001, 24, 0x100, b, c, 0);
    } else {
        mData = (char *)malloc(n);
        if (mData != 0) {
            mSize = n;
            const char *p = (const char *)v.header();
            if (p == 0) {
                setHeader(0x10001, mSize, a, b, c, 0);
            } else {
                int len = v.totalSize();
                setHeader(0x10001, mSize, a, b, c, len);
                memcpy(mData + 24, p, len);
            }
        } else {
            debugErr("CTransTel could not get required memory [%d Bytes]", n);
        }
    }
}
int CTransTel::assign(int size, const char *data)
{
    if (data == 0)
        return -1;
    int ret = -1;
    if (size > 0x7d00) {
        if (mData != 0) {
            free(mData);
            mData = 0;
        }
        mData = (char *)malloc(24);
        mSize = 24;
        if (mData == 0) {
            debugErr("CTransTel could not get required memory [%d Bytes]", 24);
        } else {
            int b = 0;
            memcpy(&b, data + 12, 4);
            int c = 0;
            memcpy(&c, data + 16, 4);
            setHeader(0x10001, 24, 0x100, b, c, 0);
            ret = 0;
        }
    } else {
        if (mData != 0) {
            free(mData);
            mData = 0;
        }
        mData = (char *)malloc(size);
        if (mData != 0) {
            mSize = size;
            memcpy(mData, data, size);
            ret = 0;
        } else {
            debugErr("CTransTel could not get required memory [%d Bytes]", size);
        }
    }
    return ret;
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

int CTransTel::setValue(int len, const char *p)
{
    int ret = -1;
    if (p != 0 && mData != 0) {
        int sz = len + 24;
        if (mSize <= sz) {
            char *q = (char *)realloc(mData, sz);
            if (q == 0) {
                debugCrit("CTransTel:setValue could not allocate enough memory (%ld)\n", sz);
                return -1;
            }
            mSize = sz;
            mData = q;
            memcpy(mData + 4, &mSize, 4);
            memcpy(mData + 20, &len, 4);
            memcpy(mData + 24, p, len);
            ret = 0;
        } else {
            mSize = sz;
            memcpy(mData + 4, &mSize, 4);
            memcpy(mData + 20, &len, 4);
            memcpy(mData + 24, p, len);
            ret = 0;
        }
    }
    return ret;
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

void CTransTel::setHeader(int id, int size, int a, int b, int c, int d)
{
    if (mData == 0)
        return;
    int *p = (int *)mData;
    memcpy(p++, &id, 4);
    memcpy(p++, &size, 4);
    memcpy(p++, &a, 4);
    memcpy(p++, &b, 4);
    memcpy(p++, &c, 4);
    memcpy(p, &d, 4);
}

int CTransTel::append(int len, const char *p)
{
    if (p == 0)
        return -1;
    if (mData == 0)
        return -1;
    int old = mSize;
    int sz = old + len;
    char *q = (char *)realloc(mData, sz);
    if (q == 0) {
        debugErr("CTransTel:append could not allocate enough memory (%d)\n", sz);
        return -1;
    }
    mSize = sz;
    mData = q;
    memcpy(mData + 4, &mSize, 4);
    memcpy(mData + old, p, len);
    return 0;
}

CTransTel &CTransTel::operator=(const CTransTel &o)
{
    if (this != &o)
        assign(o.mSize, o.mData);
    return *this;
}
