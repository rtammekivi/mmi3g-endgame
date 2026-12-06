/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN9CBSSValueC1Ev=0x084829b8 _ZN9CBSSValueD1Ev=0x08482864 _ZN7CHBListI9CBSSValueED1Ev=0x08482884 _Z10hbListCopyI9CBSSValueEvPT_PKS1_i=0x08482f58 _ZN7CHBListI9CBSSValueE6insertEiiPKS0_=0x08482fd4 _ZN7CHBListI9CBSSValueE7reserveEi=0x08483c60 _ZN7CHBListI9CBSSValueE6resizeEiRKS0_=0x08483d2c _ZN7CHBListI9CBSSValueE5clearEv=0x08483dac _ZN7CHBListIiE6appendERKi=0x08480f10 _ZN7CHBListIiE6resizeEiRKi=0x08482ce0 _ZN7CHBListI9CBSSValueEixEi=0x08482ab8 _ZN7CHBListI9CBSSValueE6appendERKS0_=0x08483140 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN9CBSSValueC1ERKi=0x08482c34 _ZN16CBSSValueSetBaseC2Ev=0x0848157c _ZN7CHBListI9CBSSValueEC1Ev=0x084829e0 _ZN7CHBListIiEC1Ev=0x08480038 _ZNK7CHBListIiEixEi=0x08480674 _ZTV12CBSSValueSet=0x09520538 _ZN12CBSSValueSetC1ERK7CHBListIiE=0x08483174 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBString.h"
#include "CHBList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char sourceFileSGBluetoothApi[] __asm__("s_0951fb9c");

struct CBSSValue {
    CBSSValue();
    CBSSValue(const int &v);
    virtual ~CBSSValue();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int value();
    CBSSValue &operator=(const CBSSValue &e) __asm__("FUN_08482f30");
    bool setName(const CHBString &s) __asm__("FUN_08483778");
    int m_4;
    int m_8;
};

template <class T> void hbListCopy(T *dst, const T *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFileSGBluetoothApi);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template CHBList<CBSSValue>::~CHBList();
template void hbListCopy<CBSSValue>(CBSSValue *dst, const CBSSValue *src, int n);
template void CHBList<CBSSValue>::insert(int index, int n, const CBSSValue *values);
template void CHBList<CBSSValue>::reserve(int n);
template void CHBList<CBSSValue>::resize(int n, const CBSSValue &fill);
template void CHBList<CBSSValue>::clear();

template <> CBSSValue &CHBList<CBSSValue>::operator[](int i);
template <> void CHBList<int>::append(const int &value);
template <> void CHBList<int>::resize(int n, const int &fill);

template <> CHBList<CBSSValue>::CHBList();
template <> CHBList<int>::CHBList();
template <> const int &CHBList<int>::operator[](int i) const;

class CBSSValueSetBase {
public:
    CBSSValueSetBase();
    virtual ~CBSSValueSetBase();
};

class CBSSValueSet : public CBSSValueSetBase {
public:
    CBSSValueSet(const CHBList<int> &source);
    virtual ~CBSSValueSet();
    CHBList<int> &toInts() __asm__("FUN_08482d4c");
    void addName(const CHBString &s) __asm__("FUN_08483808");
    void clearAll() __asm__("FUN_08483de8");
    void addValue(const CBSSValue &v) __asm__("FUN_0848315c");

private:
    CHBList<CBSSValue> m_values;
    CHBList<int> m_ints;
};

CBSSValueSet::CBSSValueSet(const CHBList<int> &source)
{
    for (int i = 0; i < source.count(); i++) {
        CBSSValue value(source[i]);
        addValue(value);
    }
}

void CBSSValueSet::addName(const CHBString &s)
{
    CBSSValue value;
    value.setName(s);
    m_values.append(value);
}

void CBSSValueSet::clearAll()
{
    m_values.clear();
    m_ints.resize(0, 0);
}

CHBList<int> &CBSSValueSet::toInts()
{
    m_ints.resize(0, 0);
    for (int i = 0; i < m_values.count(); i++) {
        int v = m_values[i].value();
        m_ints.append(v);
    }
    return m_ints;
}
