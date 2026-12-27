/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
/* asmtree-syms: _ZTV6CValue=0x0808b550 _ZN6CValueD1Ev=0x08046a20 _ZN6CValueD0Ev=0x08046a68 _ZN6CValueC1EijjPKv=0x08047728 _ZN6CValueC1ERKS_=0x08047778 _ZN6CValueC1EPKc=0x08048254 _ZN6CValueC1Ef=0x08048334 _ZN6CValueC1El=0x080483b4 _ZN6CValueC1Ej=0x08048434 _ZN6CValueC1Ei=0x080484b4 _ZN6CValueC1Et=0x08048534 _ZN6CValueC1Es=0x080485b4 _ZN6CValueC1Eh=0x08048634 _ZN6CValueC1Eb=0x080486b4 _ZN6CValueC1EijPKv=0x08048760 _ZN6CValueC1Ejj=0x080487c0 _ZN6CValueC1EjPKvi=0x08048894 _ZN6CValueC1Ev=0x08048910 _ZN10CValueIterC1ERK6CValue=0x08046884 */
#define CVALUE_IMPL
#include <stdlib.h>
#include <string.h>
#include "CValue.h"
#include "CTrace.h"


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

bool CValue::asBool()
{
    bool ret = false;
    switch (type()) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = (mValue != 0);
        break;
    case 8: {
        float f = 0.0f;
        getBytes(4, &f);
        ret = (f != 0.0f);
        break;
    }
    }
    return ret;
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

CValue &CValue::assign(bool v)
{
    if (putBool(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(unsigned char v)
{
    if (putUChar(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(long v)
{
    if (setLong(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(short v)
{
    if (putShort(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(unsigned short v)
{
    if (putUShort(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assignInt(int v)
{
    if (putInt(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(unsigned v)
{
    if (putUInt(v) == 0)
        setType(0);
    return *this;
}

CValue &CValue::assign(float v)
{
    if (putFloat(v) == 0)
        setType(0);
    return *this;
}

signed char CValue::charValue()
{
    return asChar();
}

unsigned char CValue::ucharValue() const
{
    return const_cast<CValue *>(this)->asUChar();
}

bool CValue::boolValue()
{
    return asBool();
}

short CValue::shortValue()
{
    return asShort();
}

unsigned short CValue::ushortValue()
{
    return asUShort();
}

int CValue::intValue() const
{
    return const_cast<CValue *>(this)->asInt();
}

int CValue::isTrue() const
{
    return const_cast<CValue *>(this)->asUInt();
}

float CValue::floatValue()
{
    return asFloat();
}

void CValue::setRaw(unsigned n, const void *buf)
{
    const CValueHeader *h = (const CValueHeader *)buf;
    if ((h != 0 && n > 7) != 0) {
        if (h->size <= n - 8)
            doSet(h->type, h->sub, h->size, h + 1);
        else
            setType(0);
    }
}

CValue &CValue::operator=(const CValue &v)
{
    if (this != &v) {
        CValue &w = const_cast<CValue &>(v);
        doSet(w.type(), w.subType(), w.size(), w.payload());
    }
    return *this;
}

int CValue::isValid()
{
    return type() != 0;
}

int CValue::isNumeric()
{
    int t = type();
    return t == 1 || t == 2 || t == 4 || t == 5 || t == 6 || t == 7 || t == 8;
}

int CValue::equals(const CValue &v)
{
    int r = 0;
    int t1 = type();
    int t2 = ((CValue &)v).type();
    if (isNumeric() && ((CValue &)v).isNumeric()) {
        if ((t1 == 8 || t2 == 8) != 0) {
            r = asFloat() <= ((CValue &)v).asFloat();
        } else if (t1 == 7) {
            if (t2 == 7)
                r = asUInt() <= ((CValue &)v).asUInt();
            else if (((CValue &)v).asInt() >= 0)
                r = asUInt() <= ((CValue &)v).asUInt();
        } else if (t2 == 7) {
            if (asInt() < 0)
                r = 1;
            else
                r = asUInt() <= ((CValue &)v).asUInt();
        } else {
            r = asInt() <= ((CValue &)v).asInt();
        }
    }
    return r;
}

int CValue::greater(const CValue &v)
{
    int r = 0;
    int t1 = type();
    int t2 = ((CValue &)v).type();
    if (isNumeric() && ((CValue &)v).isNumeric()) {
        if ((t1 == 8 || t2 == 8) != 0) {
            r = asFloat() >= ((CValue &)v).asFloat();
        } else if (t1 == 7) {
            if (t2 == 7)
                r = asUInt() >= ((CValue &)v).asUInt();
            else if (((CValue &)v).asInt() >= 0)
                r = asUInt() >= ((CValue &)v).asUInt();
            else
                r = 1;
        } else if (t2 == 7) {
            if (asInt() >= 0)
                r = asUInt() >= ((CValue &)v).asUInt();
        } else {
            r = asInt() >= ((CValue &)v).asInt();
        }
    }
    return r;
}

void CValue::init(unsigned n)
{
    m12 = n + 8;
    mValue = 0;
    mHdr = (CValueHeader *)calloc(m12, 1);
    if (mHdr != 0) {
        mHdr->type = 0;
        mHdr->size = n;
    } else {
        CTrace::instance();
        CTrace::point(1400, 5);
        CTrace::log(1, "CValue::init calloc failed! Need %d bytes.\n", m12);
        m12 = 0;
    }
}

CValue::CValue(int type, unsigned sub, unsigned size, const void *data)
{
    init(4);
    doSet(type, sub, size, data);
}

CValue::CValue(const CValue &v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    *this = v;
}

int CValue::scalar()
{
    return mValue;
}

#include <sys/neutrino.h>
#include <sys/syspage.h>

extern struct qtime_entry *valQtime __asm__("d_0809aca4");
unsigned valueTimeMs() __asm__("FUN_08047b80");

unsigned valueTimeMs()
{
    struct qtime_entry *q = valQtime;
    unsigned long long ns;
    unsigned long long t;
    if (q == 0) {
        valQtime = SYSPAGE_ENTRY(qtime);
        q = valQtime;
    }
    do
        ns = q->nsec;
    while (ns != q->nsec);
    if (q->nsec_inc != 0)
        if (ns != (unsigned long long)-1)
            return ns / 1000000;
    if (ClockTime_r(CLOCK_MONOTONIC, 0, &t) != 0)
        return 0;
    return t / 1000000;
}

class CValueIter {
public:
    CValueIter(const CValue &v);
    void reset(int recurse) __asm__("FUN_0804681c");
    int done() __asm__("FUN_0804680a");
    CValue next(int *key) __asm__("FUN_080468b8");

    CValue mValue;
    char *mCur;
    char *mEnd;
    int mDone;
    int mRecurse;
};

extern CValue invalidValue __asm__("d_0809ac94");

int CValueIter::done()
{
    return mDone;
}

void CValueIter::reset(int recurse)
{
    mCur = (char *)mValue.payload();
    mRecurse = recurse;
    char *p = 0;
    mDone = 0;
    if (mValue.type() == 11 && (p = (char *)mValue.payload()) != 0) {
        mEnd = p + mValue.size();
        return;
    }
    mEnd = p;
    mDone = 1;
}

CValueIter::CValueIter(const CValue &v)
    : mValue(v), mCur(0), mEnd(0), mDone(1), mRecurse(0)
{
    reset(1);
}

CValue CValueIter::next(int *key)
{
    if (mDone == 0 && mCur != 0) {
        if (mEnd == 0) {
            mDone = 1;
            return CValue(mValue);
        }
        int k = 0;
        short t = 0;
        unsigned short s = 0;
        unsigned n = 0;
        do {
            memcpy(&k, mCur, 4);
            mCur += 4;
            memcpy(&t, mCur, 2);
            mCur += 2;
            memcpy(&s, mCur, 2);
            mCur += 2;
            memcpy(&n, mCur, 4);
            mCur += 4;
        } while (t == 11 && mRecurse != 0);
        char *d = mCur;
        mCur = d + n;
        if (t > 11 || mCur > mEnd)
            mDone = 1;
        else {
            mDone = mCur == mEnd;
            if (key != 0)
                *key = k;
            return CValue(t, s, n, d);
        }
    }
    if (key != 0)
        *key = -1;
    return CValue(invalidValue);
}

void CValue::touch()
{
    CValueHeader *h = mHdr;
    if (__builtin_expect(h != 0, 0)) {
        h->sub = valueTimeMs();
        if (mHdr->sub == 0)
            mHdr->sub = 1;
    }
}

void CValue::setType(short type)
{
    if (mHdr != 0) {
        mHdr->type = type;
        mHdr->size = 0;
    }
    touch();
    mValue = 0;
}

CValue &CValue::operator=(const char *s)
{
    mValue = 0;
    if (s == 0) {
        setType(0);
        touch();
        return *this;
    }
    doSet(10, 0, strlen(s) + 1, s);
    touch();
    return *this;
}

int CValue::setData(const void *buf, int n)
{
    mValue = 0;
    int r = doSet(10, 0, n, buf);
    touch();
    return r;
}

int CValue::setBytes(const void *buf, int n)
{
    mValue = 0;
    int r = doSet(10, 0, n, buf);
    touch();
    return r;
}

CValue::CValue(const char *s)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    if (s != 0)
        setBytes(s, strlen(s) + 1);
}

int CValue::putDouble(double v)
{
    float f = v;
    int r = doSet(8, 0, 4, &f);
    touch();
    return r;
}

int CValue::putFloat(float v)
{
    int r = doSet(8, 0, 4, &v);
    touch();
    return r;
}

CValue::CValue(float v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putFloat(v);
}

int CValue::setLong(long v)
{
    int r = doSet(3, 0, 4, &v);
    touch();
    return r;
}

CValue::CValue(long v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    setLong(v);
}

int CValue::putUInt(unsigned v)
{
    int r = doSet(7, 0, 4, &v);
    touch();
    return r;
}

CValue::CValue(unsigned v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putUInt(v);
}

int CValue::putInt(int v)
{
    int r = doSet(6, 0, 4, &v);
    touch();
    return r;
}

CValue::CValue(int v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putInt(v);
}

int CValue::putUShort(unsigned short v)
{
    int r = doSet(5, 0, 2, &v);
    touch();
    return r;
}

CValue::CValue(unsigned short v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putUShort(v);
}

int CValue::putShort(short v)
{
    int r = doSet(4, 0, 2, &v);
    touch();
    return r;
}

CValue::CValue(short v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putShort(v);
}

int CValue::putUChar(unsigned char v)
{
    int r = doSet(2, 0, 1, &v);
    touch();
    return r;
}

CValue::CValue(unsigned char v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putUChar(v);
}

int CValue::putBool(bool v)
{
    int r = doSet(1, 0, 1, &v);
    touch();
    return r;
}

CValue::CValue(bool v)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    putBool(v);
}

CValue::CValue(int type, unsigned size, const void *data)
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    doSet(type, 0, size, data);
    touch();
}

CValue::CValue(unsigned n, const void *data, int raw)
    : mHdr(0), mValue(0), m12(0)
{
    init(n);
    if (raw != 0) {
        setRaw(n, data);
        return;
    }
    doSet(10, 0, n, data);
    touch();
}

CValue::CValue()
    : mHdr(0), mValue(0), m12(0)
{
    init(4);
    touch();
}

float CValue::asFloat()
{
    float f = 0;
    switch (type()) {
    case 2: case 5: case 7:
        f = (unsigned)mValue;
        break;
    case 1: case 3: case 4: case 6:
        f = mValue;
        break;
    case 8:
        getBytes(4, &f);
        break;
    }
    return f;
}

double CValue::asDouble()
{
    double d = 0;
    switch (type()) {
    case 1: case 3: case 4: case 6:
        d = mValue;
        break;
    case 2: case 5: case 7:
        d = (unsigned)mValue;
        break;
    case 8: {
        float f = 0;
        getBytes(4, &f);
        d = f;
        break;
    }
    }
    return d;
}

void CValue::update(unsigned n, const void *data)
{
    if (data == 0) {
        mValue = 0;
        return;
    }
    switch (type()) {
    case 0:
    case 9:
    case 10:
        mValue = 0;
        break;
    case 1:
        if (n >= 1)
            mValue = *(const signed char *)data;
        break;
    case 2:
        if (n >= 1)
            mValue = *(const unsigned char *)data;
        break;
    case 3:
        if (n >= 4)
            memcpy(&mValue, data, 4);
        break;
    case 4:
        if (n >= 2) {
            short v = 0;
            memcpy(&v, data, 2);
            mValue = v;
        }
        break;
    case 5:
        if (n >= 2) {
            unsigned short v = 0;
            memcpy(&v, data, 2);
            mValue = v;
        }
        break;
    case 6:
        if (n >= 4)
            memcpy(&mValue, data, 4);
        break;
    case 7:
        if (n >= 4)
            memcpy(&mValue, data, 4);
        break;
    case 8:
        if (n >= 4) {
            float f = 0.0f;
            memcpy(&f, data, 4);
            mValue = (unsigned)f;
        }
        break;
    default:
        mValue = 0;
        break;
    }
}

CValue CValue::member(int key)
{
    CValue ret(invalidValue);
    if (type() == 11) {
        char *p = (char *)payload();
        if (p != 0) {
            char *end = p + size();
            int id = 0;
            short t = 0;
            unsigned short sub = 0;
            unsigned sz = 0;
            do {
                memcpy(&id, p, 4);
                p += 4;
                memcpy(&t, p, 2);
                p += 2;
                memcpy(&sub, p, 2);
                p += 2;
                memcpy(&sz, p, 4);
                p += 4;
                if (id != key && t != 11)
                    p += sz;
            } while (p != end && id != key);
            if (id == key)
                ret = CValue(t, sub, sz, p);
        }
    }
    return ret;
}

CValue CValue::at(unsigned idx)
{
    if (type() == 9) {
        unsigned count = 0;
        memcpy(&count, payload(), 4);
        if (idx < count) {
            short t = 0;
            unsigned short sub = 0;
            unsigned sz = 0;
            unsigned off = 4;
            for (unsigned i = 0; i <= idx; i++) {
                memcpy(&sz, (char *)payload() + off + 4, 4);
                off += sz + 8;
            }
            memcpy(&t, (char *)payload() + off - sz - 8, 2);
            memcpy(&sub, (char *)payload() + off - sz - 6, 2);
            void *p = (char *)payload() + off - sz;
            return CValue(t, sub, sz, p);
        }
    } else if (idx == 0) {
        return *this;
    }
    return invalidValue;
}

int CValue::add(int delta, unsigned idx)
{
    int ret = 0;
    switch (type()) {
    case 1:
        assignChar(asChar() + delta);
        ret = 1;
        break;
    case 2: {
        unsigned char c = asUChar();
        c += delta;
        assign(c);
        ret = 1;
        break;
    }
    case 4:
        assign((short)(asShort() + delta));
        ret = 1;
        break;
    case 5: {
        unsigned short s = asUShort();
        s += delta;
        assign(s);
        ret = 1;
        break;
    }
    case 6:
        assignInt(asInt() + delta);
        ret = 1;
        break;
    case 7:
        assignUInt(asUInt() + delta);
        ret = 1;
        break;
    case 8: {
        float f = asFloat();
        assignFloat((float)delta + f);
        ret = 1;
        break;
    }
    case 9: {
        CValue e = at(idx);
        int t = e.mHdr ? e.mHdr->type : 0;
        if (t != 9) {
            ret = e.add(delta, 0);
            if (ret != 0)
                ret = setElement(&e, idx);
        }
        break;
    }
    }
    return ret;
}

CValue::CValue(const unsigned count, const unsigned elemSize)
    : mHdr(0), mValue(0), m12(0)
{
    init(count * (elemSize + 8) + 4);
    if (mHdr != 0) {
        mHdr->type = 9;
        memcpy(mHdr ? (char *)mHdr + 8 : 0, &count, 4);
        mHdr->size = 4;
        const unsigned zero = 0;
        for (unsigned i = 0; i < count; i++) {
            CValueHeader *h = mHdr;
            unsigned n = h ? h->size + 8 : 0;
            memcpy((char *)h + n, &zero, 4);
            mHdr->size += 4;
            h = mHdr;
            n = h ? h->size + 8 : 0;
            memcpy((char *)h + n, &elemSize, 4);
            mHdr->size += elemSize + 4;
        }
        touch();
    }
}

int CValue::doSet(short type, unsigned sub, unsigned size, const void *data)
{
    int ret = 0;

    if ((data != 0 && size != 0) != 0) {
        int ok = 1;
        unsigned need = size + 8;
        if ((unsigned)m12 < need) {
            unsigned cap = need;
            CValueHeader *p = mHdr != 0 ? (CValueHeader *)realloc(mHdr, need) : 0;
            if (p != 0) {
                m12 = cap;
                mHdr = p;
            } else {
                ok = 0;
                CTrace::instance();
                CTrace::point(0x578, 5);
                CTrace::log(1, "CValue::doSet realloc failed! Need %d bytes.\n", need);
            }
        }
        void *dst;
        if (ok != 0 && (dst = payload()) != 0 && mHdr != 0) {
            mHdr->type = type;
            mHdr->sub = sub;
            mHdr->size = size;
            memcpy(dst, data, size);
            update(size, data);
            ret = 1;
        } else {
            setType(0);
        }
    } else {
        setType(0);
    }
    return ret;
}

void CValue::resize(unsigned n)
{
    unsigned need = n + 8;
    int ok = 1;
    unsigned old = size();
    if ((unsigned)m12 == need)
        return;
    CValueHeader *p = 0;
    if (mHdr != 0)
        p = (CValueHeader *)realloc(mHdr, need);
    if (p == 0) {
        ok = 0;
        CTrace::instance();
        CTrace::point(0x578, 5);
        CTrace::log(1, "CValue::resize realloc failed! Need %d bytes.\n", need);
    } else {
        m12 = need;
        mHdr = p;
    }
    if (ok && mHdr != 0) {
        mHdr->size = n;
        if (n >= old) {
            touch();
            return;
        }
        mHdr->type = 10;
        char *d = (char *)payload();
        if (d != 0) {
            for (unsigned i = 0; i < n; i++)
                d[i] = 0;
        }
    } else {
        setType(0);
    }
    touch();
}

void CValue::append(int key, const CValue &v)
{
    int t = type();
    if ((this != &v && t == 11) != 0) {
        int ok = 1;
        unsigned need = ((CValue &)v).totalSize() + 4;
        if ((unsigned)m12 - totalSize() < need) {
            unsigned sz = need + totalSize();
            CValueHeader *p = 0;
            if (mHdr != 0)
                p = (CValueHeader *)realloc(mHdr, sz);
            if (p != 0) {
                m12 = sz;
                mHdr = p;
            } else {
                ok = 0;
                CTrace::instance();
                CTrace::point(0x578, 5);
                CTrace::log(1, "CValue::append realloc failed! Need %d bytes.\n", sz);
            }
        }
        if (ok && mHdr != 0) {
            CValueHeader *vh = ((CValue &)v).header();
            if (vh != 0) {
                CValueHeader *h = header();
                if (h != 0) {
                    memcpy((char *)h + totalSize(), &key, 4);
                    mHdr->size += 4;
                    memcpy((char *)h + totalSize(), vh, ((CValue &)v).totalSize());
                    mHdr->size += ((CValue &)v).totalSize();
                    touch();
                    return;
                }
                setType(0);
            }
        } else {
            setType(0);
        }
        touch();
    }
}

int CValue::setElement(const CValue *v, unsigned idx)
{
    int ret = 0;
    if (type() == 9) {
        unsigned count = 0;
        char *p = (char *)payload();
        if (p != 0) {
            memcpy(&count, p, 4);
            if (idx < count) {
                int ok = 1;
                unsigned sz = 0;
                unsigned off = 4;
                for (unsigned i = 0; i <= idx; i++) {
                    memcpy(&sz, p + off + 4, 4);
                    off += sz + 8;
                }
                unsigned vsz = ((CValue *)v)->size();
                if (vsz < sz) {
                    if (idx + 1 < count)
                        memmove(p + off - (sz - vsz), p + off, size() - off);
                    if (mHdr != 0)
                        mHdr->size -= sz - vsz;
                    else
                        ok = 0;
                } else if (vsz > sz) {
                    unsigned need = size() + vsz - sz + 8;
                    if ((unsigned)m12 < need) {
                        CValueHeader *h = 0;
                        if (mHdr != 0)
                            h = (CValueHeader *)realloc(mHdr, need);
                        if (h != 0) {
                            m12 = need;
                            mHdr = h;
                        } else {
                            ok = 0;
                            CTrace::instance();
                            CTrace::point(0x578, 5);
                            CTrace::log(1, "CValue::doSet realloc failed! Need %d bytes.\n", need);
                        }
                    }
                    if (ok) {
                        if (idx + 1 < count) {
                            char *p2 = (char *)payload();
                            if (p2 != 0)
                                memmove(p2 + off + (vsz - sz), p2 + off, size() - off);
                            else
                                ok = 0;
                        }
                        if (mHdr != 0)
                            mHdr->size += vsz - sz;
                        else
                            ok = 0;
                    }
                }
                if (ok) {
                    ret = 0;
                    CValueHeader *vh = ((CValue *)v)->header();
                    if (vh != 0) {
                        char *p3 = (char *)payload();
                        if (p3 != 0) {
                            memcpy(p3 + off - sz - 8, vh, ((CValue *)v)->totalSize());
                            ret = 1;
                        }
                    }
                } else {
                    ret = 0;
                    setType(0);
                }
                touch();
            }
        }
    } else if (idx == 0) {
        if (this != v) {
            ret = doSet(((CValue *)v)->type(), 0, ((CValue *)v)->size(), ((CValue *)v)->payload());
            touch();
        }
    }
    return ret;
}

unsigned CValue::fill(unsigned n, char c)
{
    unsigned ret = 0;
    if (type() == 10) {
        unsigned m = size();
        if (m > n)
            m = n;
        if (m != 0) {
            char *p = (char *)payload();
            if (p != 0) {
                for (unsigned i = 0; i < m; i++)
                    p[i] = c;
                ret = m;
                touch();
            }
        }
    }
    return ret;
}

void valueInit(CValue *v) __asm__("FUN_08048910");
void valueExit(CValue *v) __asm__("FUN_08046a20");

void staticInit(int init, int prio) __asm__("FUN_08048948");
void globalInit() __asm__("FUN_080489a8");
void globalExit() __asm__("FUN_080489c4");

void staticInit(int init, int prio)
{
    if (int c = (prio == 0xffff) & (init == 1))
        valueInit(&invalidValue);
    if (int c = (prio == 0xffff) & (init == 0))
        valueExit(&invalidValue);
}

void globalInit()
{
    staticInit(1, 0xffff);
}

void globalExit()
{
    staticInit(0, 0xffff);
}
