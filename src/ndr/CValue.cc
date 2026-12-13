/* asmtree-syms: _ZTV6CValue=0x0808b550 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueD0Ev=0x08046a68 */
#include <stdlib.h>
#include <string.h>
#include "CValue.h"

void *CValue::payload()
{
    if (mHdr)
        return (char *)mHdr + 8;
    return 0;
}

CValueHeader *CValue::header()
{
    return mHdr;
}

unsigned CValue::totalSize()
{
    unsigned n = 0;
    if (mHdr)
        n = mHdr->size + sizeof(CValueHeader);
    return n;
}

CValue::~CValue()
{
    if (mHdr != 0) {
        free(mHdr);
        mHdr = 0;
    }
    m12 = 0;
    mValue = 0;
}

signed char CValue::asChar()
{
    return mValue;
}

unsigned char CValue::asUChar()
{
    return mValue;
}

short CValue::asShort()
{
    return mValue;
}

unsigned short CValue::asUShort()
{
    return mValue;
}

int CValue::asInt()
{
    return mValue;
}

unsigned CValue::asUInt()
{
    return mValue;
}

unsigned CValue::getBytes(unsigned n, void *buf)
{
    unsigned ret = 0;
    unsigned sz = size();
    if ((buf != 0 && n != 0) != 0) {
        if (sz != 0) {
            ret = sz;
            if (sz > n)
                ret = n;
            void *p = payload();
            if (p != 0)
                memcpy(buf, p, ret);
            else
                ret = 0;
        }
    }
    return ret;
}

int CValue::get(unsigned n, void *buf)
{
    return getBytes(n, buf);
}

int CValue::get2(unsigned n, void *buf)
{
    return getBytes(n, buf);
}

int CValue::size()
{
    int n = 0;
    if (mHdr)
        n = mHdr->size;
    return n;
}

int CValue::type()
{
    int t = 0;
    if (mHdr)
        t = mHdr->type;
    return t;
}

unsigned CValue::subType()
{
    unsigned t = 0;
    if (mHdr)
        t = mHdr->sub;
    return t;
}

int CValue::toInt()
{
    int v = 0;
    if (type() == 9)
        memcpy(&v, payload(), sizeof(v));
    return v;
}
