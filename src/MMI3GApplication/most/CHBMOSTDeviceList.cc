/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN18CHBMOSTInstanceKeyC1Ev=0x08062fd4 _ZN18CHBMOSTInstanceKeyC1ERKS_=0x08063010 _ZN17CHBMOSTFunctionIdC1Ev=0x080659f4 _ZN17CHBMOSTFunctionIdC1ERKS_=0x08065a30 _ZN16CHBMOSTAttributeC1ERKhRKs=0x08065ad4 _ZN7CHBListI18CHBMOSTInstanceKeyEC1ERKS1_=0x08062cf8 _ZN7CHBListI17CHBMOSTFunctionIdEC1ERKS1_=0x080637c0 _Z10hbListCopyI18CHBMOSTInstanceKeyEvPT_PKS1_i=0x08062c80 _Z10hbListCopyI17CHBMOSTFunctionIdEvPT_PKS1_i=0x08063748 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Z10hbListCopyItEvPT_PKS0_i=0x0806234c _Z10hbListCopyIhEvPT_PKS0_i=0x08065a68 _ZN7CHBListItE7reserveEi=0x08062744 _ZN7CHBListIhE7reserveEi=0x080667d0 _ZN7CHBListItE6removeEii=0x0806451c _ZN7CHBListItE6insertEiiPKt=0x08064668 _ZN7CHBListIhE6insertEiiPKh=0x080669f4 _ZN9CHBStringD1Ev=0x08077774 _Z10hbListCopyI9CHBStringEvPT_PKS1_i=0x08064b88 _ZN7CHBListI9CHBStringE6insertEiiPKS0_=0x08064c00 */
#include "CHBList.h"
#include "CHBString.h"

struct CHBMOSTInstanceKey {
    CHBMOSTInstanceKey();
    CHBMOSTInstanceKey(const CHBMOSTInstanceKey &other);
    ~CHBMOSTInstanceKey() {}

    unsigned short m_queueId;
    unsigned char m_instanceId;
};

CHBMOSTInstanceKey::CHBMOSTInstanceKey(const CHBMOSTInstanceKey &other)
    : m_queueId(other.m_queueId), m_instanceId(other.m_instanceId)
{
}

struct CHBMOSTFunctionId {
    CHBMOSTFunctionId();
    CHBMOSTFunctionId(const CHBMOSTFunctionId &other);
    ~CHBMOSTFunctionId() {}

    unsigned short m_queueId;
    unsigned short m_functionId;
};

CHBMOSTFunctionId::CHBMOSTFunctionId(const CHBMOSTFunctionId &other)
    : m_queueId(other.m_queueId), m_functionId(other.m_functionId)
{
}

struct CHBMOSTAttribute {
    CHBMOSTAttribute(const unsigned char &key, const short &value);

    unsigned char m_key;
    short m_value;
};

CHBMOSTAttribute::CHBMOSTAttribute(const unsigned char &key, const short &value) : m_key(key), m_value(value)
{
}

template CHBList<CHBMOSTInstanceKey>::CHBList(const CHBList &other);
template CHBList<CHBMOSTFunctionId>::CHBList(const CHBList &other);
template void CHBList<unsigned short>::reserve(int n);
template void CHBList<unsigned char>::reserve(int n);
template void CHBList<unsigned short>::remove(int first, int last);
template void CHBList<unsigned short>::insert(int index, int n, const unsigned short *values);
template void CHBList<unsigned char>::insert(int index, int n, const unsigned char *values);
template void CHBList<CHBString>::insert(int index, int n, const CHBString *values);
